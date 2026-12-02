#ifndef GRID_H
#define GRID_H

#include <stdbool.h>
#include <stddef.h>
#include "raylib.h"

/**
 * Represents a position on the grid using row and column indexes.
 */
typedef struct {
    int row;
    int column;
} grid_position_t;

/**
 * Configuration for a grid, including screen size, grid size, padding, and colors.
 */
typedef struct {
    int screen_width;
    int screen_height;
    float max_width;
    float max_height;
    float padding;
    float tile_gap;
    Color background_color;
    Color panel_color;
    Color tile_color;
} grid_config_t;

/** Color and state stored for one grid tile. */
typedef struct {
    Color color;
} grid_tile_t;

/**
 * Grid dimensions, layout configuration, and tile storage.
 *
 * Tile storage is a row-major array with rows * columns elements. The grid
 * owns that array; callers should use DestroyGrid rather than freeing it.
 */
typedef struct grid_t {
    size_t rows;
    size_t columns;
    grid_config_t config;
    grid_tile_t *tiles;
} grid_t;

/**
 * Gets the default grid configuration.
 *
 * @return The default 900x900 screen, 720x720 grid, padding, and color values.
 */
// Check definition in grid.c for the default values.
grid_config_t GenerateConfig(void);

/**
 * Creates a new grid.
 *
 * @param rows Number of grid rows.
 * @param columns Number of grid columns.
 * @param config Configuration to copy, or NULL to use the defaults.
 * @return A new grid, or NULL when allocation fails or a dimension is zero.
 */
grid_t *CreateGrid(size_t rows, size_t columns, const grid_config_t *config);

/**
 * Releases all memory owned by a grid.
 *
 * @param grid Grid to destroy; NULL is safely ignored.
 */
void DestroyGrid(grid_t *grid);

/**
 * Moves a position while preventing movement outside the grid.
 *
 * @param grid Grid used to validate the move.
 * @param position Position to move and update.
 * @param row_change Number of rows to move.
 * @param column_change Number of columns to move.
 * @return true when the destination is valid, or false when the move is invalid.
 */
bool GridMovePosition(const grid_t *grid, grid_position_t *position, int row_change, int column_change);

/**
 * Draws the grid panel and all of its tiles.
 *
 * @param grid Grid to draw.
 */
void GridDraw(grid_t *grid);

/**
 * Draws a texture proportionally inside a grid tile.
 *
 * @param grid Grid that contains the destination tile.
 * @param position Tile position for the texture.
 * @param texture Texture to draw.
 */
void GridDrawTexture(const grid_t *grid, grid_position_t position, Texture2D texture);

/**
 * Checks for equality between two grid positions.
 *
 * @param pos1 First position to compare.
 * @param pos2 Second position to compare.
 * @return true if the positions are equal, false otherwise.
 */
bool positionsAreEqual(grid_position_t pos1, grid_position_t pos2);

/**
 * Generates a random position to draw the coin at.
 *
 * @param grid Grid to query.
 * @return The position of the created coin.
 */
grid_position_t generateCoinPosition(int maxRows, int maxColumns);

#endif
