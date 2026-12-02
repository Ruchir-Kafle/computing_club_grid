#include "grid.h"

#include <stdio.h>
#include <stdlib.h>



// constant variables
const int GRID_ROWS = 20;
const int GRID_COLUMNS = 20;



// create coin implementation
grid_position_t generateCoinPosition(int maxRows, int maxColumns) {
    const int row = rand() % maxRows;
    const int column = rand() % maxColumns;

    grid_position_t coin_position = { row, column };
    return coin_position;
}



// load character implementation with checking
// this can be ignored
static Texture2D LoadCharacter(void)
{
    if (FileExists("assets/luigi.png")) {
        return LoadTexture("assets/luigi.png");
    }

    return (Texture2D){ 0 };
}
// getting current background color of the grid, this is for the multiple config examples in this code
// this can be ignored
Color GridGetBackground(const grid_t *grid)
{
    return grid != NULL ? grid->config.background_color :
                          GenerateConfig().background_color;
}
// custom grid configurations example and implementation
// this can be ignored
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



// main. (omg, revoluntionary comment)
int main(void)
{
    // creating grid/configs
    // this can be ignored
    int preset = 0;
    grid_config_t config = CustomConfigs(preset);
    grid_t *grid = CreateGrid(GRID_ROWS, GRID_COLUMNS, &config);
    if (grid == NULL) {
        fputs("Could not create grid\n", stderr);
        return EXIT_FAILURE;
    }


    // Texture loading needs the graphics context created by InitWindow.
    InitWindow(config.screen_width, config.screen_height, "Grid Example");
    SetTargetFPS(60);

    // points
    int points = 0;
    char *points_text = "Points: 0";

    // creating character and checking for if it exists
    Texture2D character = LoadCharacter();
    // character position in middle of the board
    grid_position_t character_position = { GRID_ROWS / 2, GRID_COLUMNS / 2 };
    if (character.id == 0) {
        fputs("Could not load assets/luigi.png\n", stderr);
        DestroyGrid(grid);
        CloseWindow();
        return EXIT_FAILURE;
    }

    // creating coin texture and selecting its starting position
    Texture2D coin_texture = LoadTexture("assets/coin.png");
    grid_position_t coin_position = generateCoinPosition(GRID_ROWS, GRID_COLUMNS);
    if (coin_texture.id == 0) {
        fputs("Could not load assets/coin.png\n", stderr);
        UnloadTexture(character);
        DestroyGrid(grid);
        CloseWindow();
        return EXIT_FAILURE;
    }

    // game loop
    while (!WindowShouldClose()) {
        // ignore this, this code is for changing grid configs and is an example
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


        // moving character with arrow keys
        if (IsKeyPressed(KEY_UP)) GridMovePosition(grid, &character_position, -1, 0);
        if (IsKeyPressed(KEY_RIGHT)) GridMovePosition(grid, &character_position, 0, 1);
        if (IsKeyPressed(KEY_DOWN)) GridMovePosition(grid, &character_position, 1, 0);
        if (IsKeyPressed(KEY_LEFT)) GridMovePosition(grid, &character_position, 0, -1);

        
        // checking for collision between character and coin
        if (positionsAreEqual(character_position, coin_position)) {
            coin_position = generateCoinPosition(GRID_ROWS, GRID_COLUMNS);
            points++;
            points_text = TextFormat("Points: %i", points);
        }


        // drawing
        BeginDrawing();

            // flat background that is the same color as the current grid background
            ClearBackground(GridGetBackground(grid));
            // draw grid
            GridDraw(grid);
            // draw character on the grid
            GridDrawTexture(grid, character_position, character);
            // draw coin on the grid
            GridDrawTexture(grid, coin_position, coin_texture);
            // text, this can be ignored
            DrawText("Arrows: move    1-3: change grid configuration", 16, 16, 20, RAYWHITE);
            DrawText(points_text, 16, 56, 20, RAYWHITE);

        EndDrawing();
    }

    // freeing memory
    UnloadTexture(character);
    UnloadTexture(coin_texture);
    DestroyGrid(grid);
    CloseWindow();
    return EXIT_SUCCESS;
}
