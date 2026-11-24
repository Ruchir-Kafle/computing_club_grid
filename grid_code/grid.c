#include "grid.h"

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

grid_config_t GenerateConfig(void)
{
    return (grid_config_t){
        .screen_width = 900,
        .screen_height = 900,
        .max_width = 720.0f,
        .max_height = 720.0f,
        .padding = 10.0f,
        .tile_gap = 2.0f,
        .background_color = { 18, 20, 31, 255 },
        .panel_color = { 29, 33, 48, 255 },
        .tile_color = { 43, 48, 65, 255 }
    };
}

static bool GridConfigIsValid(const grid_config_t *config)
{
    return config->screen_width > 0 && config->screen_height > 0 &&
           isfinite(config->max_width) && config->max_width > 0.0f &&
           isfinite(config->max_height) && config->max_height > 0.0f &&
           isfinite(config->padding) && config->padding >= 0.0f &&
           isfinite(config->tile_gap) && config->tile_gap >= 0.0f &&
           config->max_width > config->padding * 2.0f &&
           config->max_height > config->padding * 2.0f;
}

grid_t *CreateGrid(size_t rows, size_t columns, const grid_config_t *config)
{
    if (rows == 0 || columns == 0 || rows > INT_MAX || columns > INT_MAX ||
        columns > SIZE_MAX / rows) {
        return NULL;
    }

    const grid_config_t selected_config =
        config != NULL ? *config : GenerateConfig();
    if (!GridConfigIsValid(&selected_config)) {
        return NULL;
    }

    if (selected_config.tile_gap * (float)(columns - 1) >=
            selected_config.max_width - 2.0f * selected_config.padding ||
        selected_config.tile_gap * (float)(rows - 1) >=
            selected_config.max_height - 2.0f * selected_config.padding) {
        return NULL;
    }

    const size_t tile_count = rows * columns;
    if (tile_count > SIZE_MAX / sizeof(grid_tile_t)) {
        return NULL;
    }

    grid_t *grid = malloc(sizeof(*grid));
    if (grid == NULL) {
        return NULL;
    }

    grid->tiles = malloc(tile_count * sizeof(*grid->tiles));
    if (grid->tiles == NULL) {
        free(grid);
        return NULL;
    }

    grid->rows = rows;
    grid->columns = columns;
    grid->config = selected_config;
    for (size_t i = 0; i < tile_count; ++i) {
        grid->tiles[i].color = selected_config.tile_color;
    }

    return grid;
}

void DestroyGrid(grid_t *grid)
{
    if (grid == NULL) {
        return;
    }

    free(grid->tiles);
    free(grid);
}

static bool GridIsValidPosition(const grid_t *grid, grid_position_t position)
{
    return grid != NULL && position.row >= 0 && position.column >= 0 &&
           (size_t)position.row < grid->rows &&
           (size_t)position.column < grid->columns;
}

bool GridMovePosition(const grid_t *grid, grid_position_t *position,
                      int row_change, int column_change)
{
    if (grid == NULL || position == NULL ||
        !GridIsValidPosition(grid, *position)) {
        return false;
    }

    const long long next_row = (long long)position->row + row_change;
    const long long next_column = (long long)position->column + column_change;
    if (next_row < 0 || next_row >= (long long)grid->rows ||
        next_column < 0 || next_column >= (long long)grid->columns) {
        return false;
    }

    position->row = (int)next_row;
    position->column = (int)next_column;
    return true;
}

static float GridTileSize(const grid_t *grid)
{
    const float available_width = grid->config.max_width - 2.0f * grid->config.padding;
    const float available_height = grid->config.max_height - 2.0f * grid->config.padding;
    const float tile_width =
        (available_width - grid->config.tile_gap * (float)(grid->columns - 1)) /
        (float)grid->columns;
    const float tile_height =
        (available_height - grid->config.tile_gap * (float)(grid->rows - 1)) /
        (float)grid->rows;
    return fminf(tile_width, tile_height);
}

static Rectangle GridPanelRect(const grid_t *grid)
{
    const float tile_size = GridTileSize(grid);
    const float grid_width = (float)grid->columns * tile_size +
                             (float)(grid->columns - 1) * grid->config.tile_gap;
    const float grid_height = (float)grid->rows * tile_size +
                              (float)(grid->rows - 1) * grid->config.tile_gap;
    const float panel_width = grid_width + 2.0f * grid->config.padding;
    const float panel_height = grid_height + 2.0f * grid->config.padding;

    return (Rectangle){
        ((float)grid->config.screen_width - panel_width) / 2.0f,
        ((float)grid->config.screen_height - panel_height) / 2.0f,
        panel_width,
        panel_height
    };
}

static Rectangle GridGetTileRect(const grid_t *grid, grid_position_t position)
{
    if (!GridIsValidPosition(grid, position)) {
        return (Rectangle){ 0 };
    }

    const Rectangle panel = GridPanelRect(grid);
    const float tile_size = GridTileSize(grid);
    return (Rectangle){
        panel.x + grid->config.padding +
            (float)position.column * (tile_size + grid->config.tile_gap),
        panel.y + grid->config.padding +
            (float)position.row * (tile_size + grid->config.tile_gap),
        tile_size,
        tile_size
    };
}

Color GridGetBackground(const grid_t *grid)
{
    return grid != NULL ? grid->config.background_color :
                          GenerateConfig().background_color;
}

void GridDraw(grid_t *grid)
{
    if (grid == NULL) {
        return;
    }

    const Rectangle panel = GridPanelRect(grid);
    DrawRectangleRounded(panel, 0.035f, 12, grid->config.panel_color);
    const float tile_size = GridTileSize(grid);
    for (size_t row = 0; row < grid->rows; ++row) {
        for (size_t column = 0; column < grid->columns; ++column) {
            const Rectangle tile = {
                panel.x + grid->config.padding +
                    (float)column * (tile_size + grid->config.tile_gap),
                panel.y + grid->config.padding +
                    (float)row * (tile_size + grid->config.tile_gap),
                tile_size,
                tile_size
            };
            DrawRectangleRec(tile, grid->tiles[row * grid->columns + column].color);
        }
    }
}

void GridDrawTexture(const grid_t *grid, grid_position_t position,
                     Texture2D texture, float padding_percent)
{
    const Rectangle tile = GridGetTileRect(grid, position);
    if (tile.width <= 0.0f || texture.width <= 0 || texture.height <= 0) {
        return;
    }

    if (!isfinite(padding_percent)) {
        padding_percent = 0.0f;
    }
    if (padding_percent < 0.0f) padding_percent = 0.0f;
    if (padding_percent > 0.5f) padding_percent = 0.5f;

    const float available_size = tile.width * (1.0f - 2.0f * padding_percent);
    const float scale = fminf(available_size / (float)texture.width,
                              available_size / (float)texture.height);
    const Vector2 position_on_screen = {
        tile.x + (tile.width - (float)texture.width * scale) / 2.0f,
        tile.y + (tile.height - (float)texture.height * scale) / 2.0f
    };

    DrawTextureEx(texture, position_on_screen, 0.0f, scale, WHITE);
}
