/*

This is a test case for a bug in zsdcc where the order of operations in a loop
affects the behavior of the program.

I think the root cause of the bug is that zsdcc is generating code
which loses the effective address of the tiles array element being accessed.

*/


#include <stdio.h>

typedef unsigned char u8;

#define NUM_TILES 64

#define TILE_EMPTY '-'
#define TILE_START 'S'

u8 tiles[NUM_TILES] = {
    '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-',
    '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-',
    '-', 'S', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-',
    '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-',
};

#define I4COORD(coord) ((coord) & 0x0F)
#define J4COORD(coord) ((coord) >> 4)

u8 path_start_i;
u8 path_start_j;

/*

The failing and working versions of find_path_start() differ only in the order of two operations:
annotating the start tile coordinates and removing the start tile marker from the tiles array.
In the failing version, the coordinates are annotated before the marker is removed,
while in the working version, the marker is removed before annotating the coordinates.

*/

void find_path_start_FAILING(void)
{
    // traverse all tiles, searching for the start tile
    for (u8 coord = 0; coord < NUM_TILES; coord++) {
        if (tiles[coord] == TILE_START) {
            // annotate start tile
            path_start_i = I4COORD(coord);
            path_start_j = J4COORD(coord);
            // remove start tile marker from tiles
            tiles[coord] = TILE_EMPTY;
            break;
        }
    }
}

void find_path_start_WORKING(void)
{
    // traverse all tiles, searching for the start tile
    for (u8 coord = 0; coord < NUM_TILES; coord++) {
        if (tiles[coord] == TILE_START) {
            // remove start tile marker from tiles
            tiles[coord] = TILE_EMPTY;
            // annotate start tile
            path_start_i = I4COORD(coord);
            path_start_j = J4COORD(coord);
            break;
        }
    }
}

void main(void)
{
    printf("\n");
    printf("z88dk-zsdcc-zx-order-ops-bug\n");
    printf("\n");

    // COMMENT/UNCOMMENT ONE OF THE TWO VERSIONS BELOW TO SEE
    // THE DIFFERENT BEHAVIOR IN THE OUTPUT

    find_path_start_FAILING();
    // find_path_start_WORKING();

    printf("path start: i=%d, j=%d\n", path_start_i, path_start_j);
    printf("\n");
    printf("tiles:\n");
    for (u8 j = 0; j < 4; j++) {
        for (u8 i = 0; i < 16; i++) {
            printf("%c", tiles[j * 16 + i]);
        }
        printf("\n");
    }
}
