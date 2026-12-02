#include "grid.h"

#include <stdio.h>
#include <stdlib.h>


// constant variables
const int GRID_ROWS = 20;
const int GRID_COLUMNS = 20;


grid_position_t generateCoinPosition(int maxRows, int maxColumns) {
    // WRITE CODE HERE FOR CREATING THE COIN ON THE GRID AND RETURNING ITS POSITION

    // Position is returned as a grid_position_t struct with row and column indexes
    // like so: grid_position_t coin_position = { row, column };
}


int main(void)
{
    const grid_config_t config = GenerateConfig();
    grid_t *grid = CreateGrid(GRID_ROWS, GRID_COLUMNS, &config);
    if (grid == NULL) {
        fputs("Could not create grid\n", stderr);
        return EXIT_FAILURE;
    }

    InitWindow(config.screen_width, config.screen_height, "Grid");
    SetTargetFPS(60);


    // STEP 1:
    // WRITE CODE HERE FOR INITIALIZING CHARACTERS/GRID/OTHER GAME OBJECTS AND STATES

    // points
    int points = 0;
    char *points_text = "Points: 0";


    while (!WindowShouldClose()) {


        // STEP 2:
        // WRITE CODE HERE FOR UPDATING CHARACTERS/GRID/OTHER GAME OBJECTS


        // STEP 4:
        // WRITE CODE HERE FOR HERE FOR CHARACTER INPUT


        // STEP 5: 
        // WRITE CODE HERE FOR CHECKING COLLISIONS BETWEEN CHARACTERS AND COINS
        
        
        // STEP 3:
        // WRITE CODE HERE FOR DRAWING AND UPDATING THE GRID
        BeginDrawing();

            ClearBackground(config.background_color);
            GridDraw(grid);
            DrawText("Points: 0", 16, 16, 20, RAYWHITE);
        
        EndDrawing();
    }

    DestroyGrid(grid);
    CloseWindow();
    return EXIT_SUCCESS;
}
