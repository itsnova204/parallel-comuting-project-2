//
// Created by Tiago Aleixo on 13/11/25.
//

//pragma once //this can lead to undefined behavior in other compilers, better not use it anymore

#ifndef PROJECT_2_ECOSYSTEM_SIMULATION_MODELS_H
#define PROJECT_2_ECOSYSTEM_SIMULATION_MODELS_H

typedef struct {
    int proc_age; //how long until reproduction
    int food_age; //only needed for foxes
} Animal;

typedef enum {
    EMPTY,
    ROCK,
    RABBIT,
    FOX
} ObjectType;

typedef struct {
    ObjectType type;
    Animal animal;
} Cell;

#endif //PROJECT_2_ECOSYSTEM_SIMULATION_MODELS_H