//
// Created by Tiago Aleixo on 13/11/25.
//

#ifndef PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H
#define PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H

#include "../include/models.h"

typedef struct {
    int row;
    int col;
} Direction;

const Direction directions[4] = {
    {-1, 0},  //North
    {0, 1},   //East
    {1, 0},   //South
    {0, -1}   //West
};


void run_simulation(const int generations_to_sim, Cell** world1, Cell** world2, int world_rows, int world_cols, int gen_proc_rabbits, int gen_proc_foxes, int gen_food_foxes);
void prepare_next_world(Cell** current_world, Cell** next_world, int world_rows, int world_cols);

void process_foxes(const int gen, Cell** current_world, Cell** next_world, const int world_rows, const int world_cols, const int gen_proc_foxes, const int gen_food_foxes);
void process_rabbits(const int gen, Cell** current_world, Cell** next_world, const int world_rows, const int world_cols, const int gen_proc_rabbits);

#endif //PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H