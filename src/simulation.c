//
// Created by Tiago Aleixo on 13/11/25.
//
#include "../include/simulation.h"

#include <stdlib.h>
#include <string.h>

#include "../include/models.h"

static int GEN_PROC_RABBITS;
static int GEN_PROC_FOXES;
static int world_rows;
static int world_cols;
static int gen;

typedef struct {
    int row; // Change in row
    int col; // Change in column
} Direction;

const Direction directions[4] = {
    {-1, 0},  //North
    {0, 1},   //East
    {1, 0},   //South
    {0, -1}   //West
};

void init_simulation(const int GEN_PROC_RABBITS_in, const int GEN_PROC_FOXES_in, Cell** current_world, const int world_rows_in, const int world_cols_in) {
    GEN_PROC_RABBITS = GEN_PROC_RABBITS_in;
    GEN_PROC_FOXES = GEN_PROC_FOXES_in;
    gen = 0;
    world_rows = world_rows_in;
    world_cols = world_cols_in;

}

void run_simulation(const int generations, Cell** current_world, Cell** next_world) {

    for (int i = 0; i < generations; i++) {
        process_generation(current_world,  next_world);
        //copy next world into current world to update current.
        memcpy(current_world, next_world, sizeof(Cell*) * world_rows);
        //reset next_world
        memset(next_world, 0, sizeof(Cell*) * world_rows);
        copy_rocks(current_world, next_world);
        //worlds reset!
    }

}

void copy_rocks(Cell** init_world, Cell** world) {
    for (int i = 0; i < world_rows; i++) {
        for (int j = 0; j < world_cols; j++) {
            if (init_world[i][j].type == ROCK) {
                world[i][j].type = ROCK;
            }
        }
    }
}

void process_generation(Cell** current_world, Cell** next_world) {
    process_rabbits(current_world, next_world);
    process_foxes(current_world, next_world);
}

//rabbit will only move to a place currently empty, if not empty then we cant move, even if in this gen it would become empty
void process_rabbits(Cell** current_world, Cell** next_world) {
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

            if (moving_rabbit.proc_age >= GEN_PROC_RABBITS) {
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

void process_foxes(Cell** current_world, Cell** next_world) {}

