#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/models.h"
#include "../include/simulation.h"

//TODO: currently using 2d array, switch to 1d array when program already working!
Cell** allocate_world(int rows, int cols) {
    Cell** world = (Cell**)malloc(rows * sizeof(Cell*));
    if (world == NULL) {
        fprintf(stderr, "Fatal: Failed to allocate memory for world rows.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < rows; i++) {
        world[i] = (Cell*)malloc(cols * sizeof(Cell));
        if (world[i] == NULL) {
            fprintf(stderr, "Fatal: Failed to allocate memory for world columns.\n");
            
            //clear the previously allocated rows to not leak memory
            for (int j = 0; j < i; j++) {
                free(world[j]);
            }
            free(world);
            exit(EXIT_FAILURE);
        }
    }
    return world;
}

void free_world(Cell** world, int rows) {
    if (world == NULL) {
        return;
    }
    for (int i = 0; i < rows; i++) {
        free(world[i]);
    }
    free(world);
}
    
int main() {
    int gen_proc_rabbits, gen_proc_foxes, gen_food_foxes, number_of_generations, rows, columns, number_of_init_objects;

    if (scanf("%d %d %d %d %d %d %d", &gen_proc_rabbits, &gen_proc_foxes, &gen_food_foxes, &number_of_generations, &rows, &columns, &number_of_init_objects) != 7) {
        fprintf(stderr, "[ERROR - MAIN]: Invalid input format on line 1.\n");
        return EXIT_FAILURE;
    }

    Cell** world1 = allocate_world(rows, columns);
    Cell** world2 = allocate_world(rows, columns);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            world1[i][j].type = EMPTY;
        }
    }

    
    for (int i = 0; i < number_of_init_objects; i++) {
        char object_name[10];
        int x, y; // x is column, y is row

        if (scanf("%9s %d %d", object_name, &x, &y) != 3) {
            fprintf(stderr, "[ERROR - MAIN]: Invalid input format on line %d.\n", i + 2);
            free_world(world1, rows);
            free_world(world2, rows);
            return EXIT_FAILURE;
        }

        if (y < 0 || y >= rows || x < 0 || x >= columns) {
            fprintf(stderr, "[ERROR - MAIN]: Object coordinates (%d, %d) are out of bounds on line %d.\n", x, y, i + 2);
            continue;
        }

        if (strcmp(object_name, "ROCK") == 0) {
            world1[y][x].type = ROCK;
        } else if (strcmp(object_name, "RABBIT") == 0) {
            world1[y][x].type = RABBIT;
            world1[y][x].animal.proc_age = 0; //rabbits start as 0 age
        } else if (strcmp(object_name, "FOX") == 0) {
            world1[y][x].type = FOX;
            world1[y][x].animal.proc_age = 0; //foxes start as 0 age
            world1[y][x].animal.food_age = 0; //at 0 hunger
        }
    }
    
    run_simulation(number_of_generations, world1, world2, rows, columns, gen_proc_rabbits, gen_proc_foxes, gen_food_foxes);


    //clean up
    free_world(world1, rows);
    free_world(world2, rows);

    return EXIT_SUCCESS;
}