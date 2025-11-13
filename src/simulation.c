//
// Created by Tiago Aleixo on 13/11/25.
//
#include "../include/simulation.h"
#include "../include/utils.h"
#include <stdlib.h>
#include <stdio.h>

const Direction directions[4] = {
    {-1, 0},  //North
    {0, 1},   //East
    {1, 0},   //South
    {0, -1}   //West
};

void prepare_next_world(Cell** current_world, Cell** next_world, int world_rows, int world_cols) {
    for (int current_row = 0; current_row < world_rows; current_row++) {
        for (int current_col = 0; current_col < world_cols; current_col++) {
            if (current_world[current_row][current_col].type == ROCK) {
                next_world[current_row][current_col].type = ROCK;
            } else {
                next_world[current_row][current_col].type = EMPTY;
            }
        }
    }
}

//rabbit will only move to a place currently empty, if not empty then we cant move, even if in this gen it would become empty
void process_rabbits(const int gen, Cell** current_world, Cell** next_world, const int world_rows, const int world_cols, const int gen_proc_rabbits) {
    for (int current_row = 0; current_row < world_rows; current_row++) {
        for (int current_col = 0; current_col < world_cols; current_col++) {
            if (current_world[current_row][current_col].type != RABBIT) {
                continue; //skip if not rabbit
            }

            Direction valid_moves[4];
            int possible_moves_count = 0;
            for (int i = 0; i < 4; i++) {
                const int next_r = current_row + directions[i].row;
                const int next_c = current_col + directions[i].col;

                //check for out of bounds
                if (next_r >= 0 && next_r < world_rows && next_c >= 0 && next_c < world_cols) {
                    //check if currently empty
                    if (current_world[next_r][next_c].type == EMPTY) {
                        valid_moves[possible_moves_count] = directions[i];
                        possible_moves_count++;
                    }
                }
            }

            int destination_row = current_row;
            int destination_col = current_col;
            Animal moving_rabbit = current_world[current_row][current_col].animal;
            moving_rabbit.proc_age++;

            if (possible_moves_count > 0) {
                const int move_index = (gen + current_row + current_col) % possible_moves_count;
                destination_row = current_row + valid_moves[move_index].row;
                destination_col = current_col + valid_moves[move_index].col;
            }

            if (moving_rabbit.proc_age >= gen_proc_rabbits) {
                //spawn new baby rabbit
                next_world[current_row][current_col].type = RABBIT;
                next_world[current_row][current_col].animal.proc_age = 0;
                moving_rabbit.proc_age = 0;
            }


            //commit section! prone to race condition, we must make sure this is atomic!
            //either omp critical or implement my own lock for the small part of the map thats relevant
            Cell* destination_cell = &next_world[destination_row][destination_col];

            if (destination_cell->type == EMPTY) {
                destination_cell->type = RABBIT;
                destination_cell->animal = moving_rabbit;
            } else { //problem!
                if (moving_rabbit.proc_age > destination_cell->animal.proc_age) {
                    //our rabbit wins!
                    destination_cell->animal = moving_rabbit;
                }

            }

        }
    }
}

//fox will first try to move to a place with a rabbit, if not possible then to an empty place
void process_foxes(const int gen, Cell** current_world, Cell** next_world, const int world_rows, const int world_cols, const int gen_proc_foxes, const int gen_food_foxes) {
    for (int current_row = 0; current_row < world_rows; current_row++) {
        for (int current_col = 0; current_col < world_cols; current_col++) {
            if (current_world[current_row][current_col].type != FOX) {
                continue;
            }

            Animal moving_fox = current_world[current_row][current_col].animal;
            moving_fox.proc_age++;
            moving_fox.food_age++;

            if (moving_fox.food_age >= gen_food_foxes) {
                continue; //fox dies :(
            }

            //first: find nearby rabbit to eat
            Direction rabbit_moves[4];
            int rabbit_moves_count = 0;
            for (int i = 0; i < 4; i++) {
                const int next_r = current_row + directions[i].row;
                const int next_c = current_col + directions[i].col;

                if (next_r >= 0 && next_r < world_rows && next_c >= 0 && next_c < world_cols) {
                    //check if rabbit
                    if (current_world[next_r][next_c].type == RABBIT) {
                        rabbit_moves[rabbit_moves_count] = directions[i];
                        rabbit_moves_count++;
                    }
                }
            }

            int destination_row = current_row;
            int destination_col = current_col;
            int ate_rabbit = 0;

            if (rabbit_moves_count > 0) {
                //fox found a rabbit to eat
                const int move_index = (gen + current_row + current_col) % rabbit_moves_count;
                destination_row = current_row + rabbit_moves[move_index].row;
                destination_col = current_col + rabbit_moves[move_index].col;
                ate_rabbit = 1;
                moving_fox.food_age = 0; //reset hunger
            } else {
                //second priority: move to empty cell
                Direction empty_moves[4];
                int empty_moves_count = 0;
                for (int i = 0; i < 4; i++) {
                    const int next_r = current_row + directions[i].row;
                    const int next_c = current_col + directions[i].col;

                    //check for out of bounds
                    if (next_r >= 0 && next_r < world_rows && next_c >= 0 && next_c < world_cols) {
                        //check if currently empty
                        if (current_world[next_r][next_c].type == EMPTY) {
                            empty_moves[empty_moves_count] = directions[i];
                            empty_moves_count++;
                        }
                    }
                }

                if (empty_moves_count > 0) {
                    const int move_index = (gen + current_row + current_col) % empty_moves_count;
                    destination_row = current_row + empty_moves[move_index].row;
                    destination_col = current_col + empty_moves[move_index].col;
                }
            }

            if (moving_fox.proc_age >= gen_proc_foxes) {
                //spawn new baby fox in original position
                next_world[current_row][current_col].type = FOX;
                next_world[current_row][current_col].animal.proc_age = 0;
                next_world[current_row][current_col].animal.food_age = moving_fox.food_age;
                moving_fox.proc_age = 0;
            }

            //commit section! prone to race condition, we must make sure this is atomic!
            Cell* destination_cell = &next_world[destination_row][destination_col];

            if (destination_cell->type == EMPTY) {
                destination_cell->type = FOX;
                destination_cell->animal = moving_fox;
            } else if (destination_cell->type == RABBIT && ate_rabbit) {
                //fox ate the rabbit
                destination_cell->type = FOX;
                destination_cell->animal = moving_fox;
            } else if (destination_cell->type == FOX) { //conflict!
                //keep the one with older procreation age
                if (moving_fox.proc_age > destination_cell->animal.proc_age) {
                    destination_cell->animal = moving_fox;
                } else if (moving_fox.proc_age == destination_cell->animal.proc_age) {
                    //same age: keep least hungry (smallest food_age)
                    if (moving_fox.food_age < destination_cell->animal.food_age) {
                        destination_cell->animal = moving_fox;
                    }
                }
            }
        }
    }
}

void run_simulation(const int generations_to_sim, Cell** world1, Cell** world2, int world_rows, int world_cols, int gen_proc_rabbits, int gen_proc_foxes, int gen_food_foxes) {

    Cell** current_world = world1;
    Cell** next_world = world2;

    for (int current_gen = 0; current_gen < generations_to_sim; current_gen++) {
        print_world(current_world, world_rows, world_cols, current_gen);

        prepare_next_world(current_world, next_world, world_rows, world_cols);

        process_rabbits(current_gen, current_world, next_world, world_rows, world_cols, gen_proc_rabbits);
        process_foxes(current_gen, current_world, next_world, world_rows, world_cols, gen_proc_foxes, gen_food_foxes);

        Cell** temp = current_world;
        current_world = next_world;
        next_world = temp;
    }

    //print final generation
    print_world(current_world, world_rows, world_cols, generations_to_sim);

    //could also probably check if gen%2==0
    if (current_world != world1) {
        for (int i = 0; i < world_rows; i++) {
             for (int j = 0; j < world_cols; j++) {
                world1[i][j] = current_world[i][j];
            }
        }
    }
}