//
// Created by Tiago Aleixo on 13/11/25.
//

#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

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

void print_world(Cell** world, int world_rows, int world_cols, int generation) {
    printf("Generation %d\n", generation);
    printf("-------   ------- -------\n");
    
    for (int r = 0; r < world_rows; r++) {
        //world map
        printf("|");
        for (int c = 0; c < world_cols; c++) {
            switch (world[r][c].type) {
                case EMPTY:
                    printf(" ");
                    break;
                case ROCK:
                    printf("*");
                    break;
                case RABBIT:
                    printf("R");
                    break;
                case FOX:
                    printf("F");
                    break;
            }
        }
        printf("| ");
        
        //age info
        printf("|");
        for (int c = 0; c < world_cols; c++) {
            switch (world[r][c].type) {
                case EMPTY:
                    printf(" ");
                    break;
                case ROCK:
                    printf("*");
                    break;
                case RABBIT:
                    printf("%d", world[r][c].animal.proc_age);
                    break;
                case FOX:
                    printf("%d", world[r][c].animal.proc_age);
                    break;
            }
        }
        printf("| ");
        
        //food info
        printf("|");
        for (int c = 0; c < world_cols; c++) {
            switch (world[r][c].type) {
                case EMPTY:
                    printf(" ");
                    break;
                case ROCK:
                    printf("*");
                    break;
                case RABBIT:
                    printf("R");
                    break;
                case FOX:
                    printf("%d", world[r][c].animal.food_age);
                    break;
            }
        }
        printf("|\n");
    }
    
    printf("-------   ------- -------\n\n");
}
