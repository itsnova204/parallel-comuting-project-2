//
// Created by Tiago Aleixo on 13/11/25.
//

#ifndef PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H
#define PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H

#include "../include/models.h"

void process_generation(int gen, Cell** current_world, Cell** next_world);
void process_rabbits(int gen, Cell** current_world, Cell** next_world);
void process_foxes(int gen, Cell** current_world, Cell** next_world);

#endif //PROJECT_2_ECOSYSTEM_SIMULATION_SIMULATION_H