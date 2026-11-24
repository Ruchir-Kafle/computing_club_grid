#include "grid.h"

#include <stdio.h>
#include <stdlib.h>

enum { GRID_ROWS = 20, GRID_COLUMNS = 20 };

static const char *const CHARACTER_IMAGE = "assets/luigi.png";

static Texture2D LoadCharacter(void)
{
    if (FileExists(CHARACTER_IMAGE)) {
        return LoadTexture(CHARACTER_IMAGE);
    }

    return (Texture2D){ 0 };
}

static grid_config_t CustomConfigs(int preset)
{
    grid_config_t config = GenerateConfig();

    switch (preset) {
        case 1:
            config.max_width = 600.0f;
            config.max_height = 600.0f;
            config.padding = 24.0f;
            config.tile_gap = 5.0f;
            config.background_color = (Color){ 20, 34, 48, 255 };
            config.panel_color = (Color){ 35, 58, 78, 255 };
            config.tile_color = (Color){ 65, 94, 112, 255 };
            break;
        case 2:
            config.max_width = 780.0f;
            config.max_height = 640.0f;
            config.padding = 8.0f;
            config.tile_gap = 1.0f;
            config.background_color = (Color){ 42, 24, 43, 255 };
            config.panel_color = (Color){ 70, 36, 68, 255 };
            config.tile_color = (Color){ 104, 56, 94, 255 };
            break;
        default:
            break;
    }

    return config;
}

int main(void)
{
    int preset = 0;
    grid_config_t config = CustomConfigs(preset);
    grid_t *grid = CreateGrid(GRID_ROWS, GRID_COLUMNS, &config);
    if (grid == NULL) {
        fputs("Could not create grid\n", stderr);
        return EXIT_FAILURE;
    }

    InitWindow(config.screen_width, config.screen_height, "Grid Example");
    SetTargetFPS(60);

    Texture2D character = LoadCharacter();
    if (character.id == 0) {
        fputs("Could not load assets/luigi.png\n", stderr);
        DestroyGrid(grid);
        CloseWindow();
        return EXIT_FAILURE;
    }

    grid_position_t position = { GRID_ROWS / 2, GRID_COLUMNS / 2 };
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) preset = 0;
        if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) preset = 1;
        if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) preset = 2;

        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1) ||
            IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2) ||
            IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) {
            config = CustomConfigs(preset);
            grid_t *new_grid = CreateGrid(GRID_ROWS, GRID_COLUMNS, &config);
            if (new_grid != NULL) {
                DestroyGrid(grid);
                grid = new_grid;
            }
        }

        if (IsKeyPressed(KEY_UP)) GridMovePosition(grid, &position, -1, 0);
        if (IsKeyPressed(KEY_RIGHT)) GridMovePosition(grid, &position, 0, 1);
        if (IsKeyPressed(KEY_DOWN)) GridMovePosition(grid, &position, 1, 0);
        if (IsKeyPressed(KEY_LEFT)) GridMovePosition(grid, &position, 0, -1);

        BeginDrawing();
        ClearBackground(GridGetBackground(grid));
        GridDraw(grid);
        GridDrawTexture(grid, position, character, 0.10f);
        DrawText("Arrows: move    1-3: change grid configuration", 16, 16, 20, RAYWHITE);
        EndDrawing();
    }

    UnloadTexture(character);
    DestroyGrid(grid);
    CloseWindow();
    return EXIT_SUCCESS;
}
