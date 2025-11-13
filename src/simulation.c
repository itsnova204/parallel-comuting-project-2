//
// Created by Tiago Aleixo on 13/11/25.
//
#include "../include/simulation.h"
#include <stdlib.h>

void prepare_next_world(Cell** current_world, Cell** next_world, int world_rows, int world_cols) {
    for (int r = 0; r < world_rows; r++) {
        for (int c = 0; c < world_cols; c++) {
            if (current_world[r][c].type == ROCK) {
                next_world[r][c].type = ROCK;
            } else {
                next_world[r][c].type = EMPTY;
            }
        }
    }
}

//rabbit will only move to a place currently empty, if not empty then we cant move, even if in this gen it would become empty
void process_rabbits(const int gen, Cell** current_world, Cell** next_world, const int world_rows, const int world_cols, const int gen_proc_rabbits) {
    for (int r = 0; r < world_rows; r++) {
        for (int c = 0; c < world_cols; c++) {
            if (current_world[r][c].type != RABBIT) {
                continue; //skip if not rabbit
            }

            Direction valid_moves[4];
            int possible_moves_count = 0;
            for (int i = 0; i < 4; i++) {
                const int next_r = r + directions[i].row;
                const int next_c = c + directions[i].col;

                //check for out of bounds
                if (next_r >= 0 && next_r < world_rows && next_c >= 0 && next_c < world_cols) {
                    //check if currently empty
                    if (current_world[next_r][next_c].type == EMPTY) {
                        valid_moves[possible_moves_count] = directions[i];
                        possible_moves_count++;
                    }
                }
            }

            int dest_r = r;
            int dest_c = c;
            Animal moving_rabbit = current_world[r][c].animal;
            moving_rabbit.proc_age++;

            if (possible_moves_count > 0) {
                const int move_index = (gen + r + c) % possible_moves_count;
                dest_r = r + valid_moves[move_index].row;
                dest_c = c + valid_moves[move_index].col;
            }

            if (moving_rabbit.proc_age >= gen_proc_rabbits) {
                //spawn new baby rabbit
                next_world[r][c].type = RABBIT;
                next_world[r][c].animal.proc_age = 0;
                moving_rabbit.proc_age = 0;
            }

            Cell* destination_cell = &next_world[dest_r][dest_c];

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

void process_foxes(const int gen, Cell** current_world, Cell** next_world, const int world_rows, const int world_cols, const int gen_proc_foxes, const int gen_food_foxes) {

}

void run_simulation(const int generations_to_sim, Cell** world1, Cell** world2, int world_rows, int world_cols, int gen_proc_rabbits, int gen_proc_foxes, int gen_food_foxes) {

    Cell** current_world = world1;
    Cell** next_world = world2;

    for (int current_gen = 0; current_gen < generations_to_sim; current_gen++) {


        prepare_next_world(current_world, next_world, world_rows, world_cols);


        process_rabbits(current_gen, current_world, next_world, world_rows, world_cols, gen_proc_rabbits);
        process_foxes(current_gen, current_world, next_world, world_rows, world_cols, gen_proc_foxes, gen_food_foxes);

        Cell** temp = current_world;
        current_world = next_world;
        next_world = temp;
    }

    //could also probably check if gen%2==0
    if (current_world != world1) {
        for (int i = 0; i < world_rows; i++) {
             for (int j = 0; j < world_cols; j++) {
                world1[i][j] = current_world[i][j];
            }
        }
    }
}