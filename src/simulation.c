//
// Created by Tiago Aleixo on 13/11/25.
//
#include "../include/simulation.h"
#include "../include/models.h"

void process_generation(int gen, Cell** current_world, Cell** next_world) {
    process_rabbits(gen, current_world, next_world);
    process_foxes(gen, current_world, next_world);
}

void process_rabbits(int gen, Cell** current_world, Cell** next_world) {

}

void process_foxes(int gen, Cell** current_world, Cell** next_world) {

}