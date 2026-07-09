/* 
 * mapgen - Map binary generator
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int rows, cols;
    int *grid;
} Map;

static FILE *fp_in = NULL, *fp_out = NULL;
static Map map = { 0 };

void cleanup(void)
{
    if (fp_in) fclose(fp_in);
    if (fp_out) fclose(fp_out);
    if (map.grid) free(map.grid);
}

void open_files(const char *file_in, const char *file_out)
{
    fp_in = fopen(file_in, "rb");
    if (fp_in == NULL) {
        fprintf(stderr, "Error: Failed to open file: %s\n", file_in);
        exit(EXIT_FAILURE);
    }

    fp_out = fopen(file_out, "wb");
    if (fp_out == NULL) {
        fprintf(stderr, "Error: Failed to open file: %s\n", file_out);
        exit(EXIT_FAILURE);
    }
}

void parse_rows_and_cols(const char *rows, const char *cols)
{
    map.rows = atoi(rows);
    map.cols = atoi(cols);

    if (map.rows <= 0 || map.cols <= 0) {
        fprintf(stderr, "Error: Failed to parse rows and cols: %s %s\n",
                rows, cols);
        exit(EXIT_FAILURE);
    }
}

void allocate_grid(void)
{
    size_t size = (size_t)map.rows * (size_t)map.cols;

    map.grid = malloc(sizeof(int) * size);
    if (map.grid == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for map grid\n");
        exit(EXIT_FAILURE);
    }
}

void parse_grid_from_csv(void)
{
    for (int row = 0; row < map.rows; row++) {
        for (int col = 0; col < map.cols; col++) {
            size_t grid_id = row * map.cols + col;

            if (fscanf(fp_in, "%d%*[, \n]", &map.grid[grid_id]) != 1) {
                fprintf(stderr, "Error: Failed to read from file-in\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

void dump_map(void)
{
    if (fwrite(&map, sizeof(int), 2, fp_out) != 2) goto err_out;

    size_t size = (size_t)map.rows * (size_t)map.cols;
    if (fwrite(map.grid, sizeof(int), size, fp_out) != size) goto err_out;

    return;

err_out:
    fprintf(stderr, "Error: Failed to write data\n");
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
    if (argc != 5) {
        fprintf(stderr, "Usage: %s [file-in] [file-out] [rows] [cols]\n",
                argv[0]);
        return 1;
    }
    atexit(cleanup);

    open_files(argv[1], argv[2]);
    parse_rows_and_cols(argv[3], argv[4]);
    allocate_grid();
    parse_grid_from_csv();
    dump_map();

    return 0;
}

