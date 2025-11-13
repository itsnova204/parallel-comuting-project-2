//
// Created by Tiago Aleixo on 13/11/25.
//

#ifndef PROJECT_2_ECOSYSTEM_SIMULATION_UTILS_H
#define PROJECT_2_ECOSYSTEM_SIMULATION_UTILS_H

#include "models.h"

Cell** allocate_world(int rows, int cols);
void free_world(Cell** world, int rows);
void print_world(Cell** world, int world_rows, int world_cols, int generation);

#endif //PROJECT_2_ECOSYSTEM_SIMULATION_UTILS_H
