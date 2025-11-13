//
// Created by Tiago Aleixo on 13/11/25.
//

#ifndef PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H
#define PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H

#include "../include/models.h"

void init_simulation(const int GEN_PROC_RABBITS_in, const int GEN_PROC_FOXES_in, Cell** current_world, const int world_rows_in, const int world_cols_in);
void run_simulation(const int generations, Cell** current_world, Cell** next_world);
void copy_rocks(Cell** init_world, Cell** world);

void process_generation(Cell** current_world, Cell** next_world);
void process_rabbits(Cell** current_world, Cell** next_world);
void process_foxes(Cell** current_world, Cell** next_world);

#endif //PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H