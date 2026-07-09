# mapbin

Simple tile-map generator/loader utility for games in C.

This utility is most effectively used as a template, or minimum starting configuration for making your own tile-map generator. I prefer the simplicity of using CSV format for input files, and tools such as `Tiled` have the ability to export with it.

## Usage

Generate a binary file from a CSV by running the generator (uses command-line arguments):
```bash
mapgen [file-in.csv] [file-out.bin] [rows] [cols]
```

Implement `mapload.h` into your project:
```C
#define MAPLOAD_IMPLEMENTATION
#include "mapload.h"
```

Read a tile-map binary file into memory:
```C
Map *map = map_load("assets/map.bin");
//...
map_free(map);
```

Example modification for adding layers:
```C
typedef struct {
    int rows, cols;
    int n_layers;
    int *grid;
} Map;

enum {
    LAYER_TERRAIN  = 1,
    LAYER_FEATURES = 2,
};

// Load map and do other things...

// Access a grid value:
int id = MAP_ID((row * LAYER_TERRAIN), (col * LAYER_TERRAIN), map->cols * map->n_layers);
```

Note: Most modifications, including the example above, will require changes to the generator and the loader. The shape of the data (the Map struct) must match in both modules.

