/*
 * mapload - Map binary loader
 */

#ifndef MAPLOAD_H
#define MAPLOAD_H

#define MAP_ID(r, c, w) ((r) * (w) + (c))

typedef struct {
    int rows, cols;
    int *grid;
} Map;

Map *map_load(const char *file_path);
void map_free(Map *map);

#endif

#ifdef MAPLOAD_IMPLEMENTATION
#ifndef MAPLOAD_IMPL_GUARD
#define MAPLOAD_IMPL_GUARD

#include <stdlib.h>
#include <stdio.h>

Map *map_load(const char *file_path)
{
    FILE *fp = fopen(file_path, "rb");
    if (fp == NULL) return NULL;

    Map *map = malloc(sizeof(Map));
    if (map == NULL) {
        fclose(fp);
        return NULL;
    }
    map->grid = NULL;

    // Read rows/cols first to allocate space for grid
    if (fread(map, sizeof(int), 2, fp) != 2) goto err_out;

    size_t size = map->rows * map->cols;
    if ((map->grid = malloc(sizeof(int) * size)) == NULL) goto err_out;
    if (fread(map->grid, sizeof(int), size, fp) != size) goto err_out;

    fclose(fp);
    return map;

err_out:
    if (map) {
        if (map->grid) free(map->grid);
        free(map);
    }
    fclose(fp);
    return NULL;
}

void map_free(Map *map)
{
    if (map == NULL) return;

    if (map->grid) free(map->grid);
    free(map);
}

#endif
#endif

