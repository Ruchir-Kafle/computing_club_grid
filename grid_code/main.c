#include "grid.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const grid_config_t config = GenerateConfig();
    grid_t *grid = CreateGrid(20, 20, &config);
    if (grid == NULL) {
        fputs("Could not create grid\n", stderr);
        return EXIT_FAILURE;
    }

    InitWindow(config.screen_width, config.screen_height, "Grid");
    SetTargetFPS(60);


    // WRITE CODE HERE FOR INITIALIZING CHARACTERS/GRID/OTHER GAME OBJECTS AND STATES


    while (!WindowShouldClose()) {


        // WRITE CODE HERE FOR DRAWING AND UPDATING THE GRID


        BeginDrawing();
        ClearBackground(GridGetBackground(grid));
        GridDraw(grid);
        EndDrawing();
    }

    DestroyGrid(grid);
    CloseWindow();
    return EXIT_SUCCESS;
}
