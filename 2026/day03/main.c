#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static const char two_squares_4x4[4][4] = {
    "#..#",
    ".##.",
    ".##.",
    "#..#"
};

static const char two_squares_5x5[5][5] = {
    "#...#",
    ".....",
    "..#.#",
    ".....",
    "#.#.#"
};

static const char two_squares_7x7[7][7] = {
    "#...#..",
    ".......",
    "..#...#",
    ".......",
    "#...#..",
    ".......",
    "..#...#"
};

static const char two_squares_mixed_5x5[5][5] = {
    ".##..",
    ".##.#",
    ".....",
    "#.##.",
    "..##."
};

static const char five_squares_5x5[5][5] = {
    "#.#.#",
    ".....",
    "#.#.#",
    ".....",
    "#.#.#"
};

static const char thirty_squares_5x5[5][5] = {
    "#####",
    "#####",
    "#####",
    "#####",
    "#####"
};

typedef struct {
    int rows;
    int cols;
} GridDimensions;

static GridDimensions get_grid_dimensions(FILE *fptr)
{
    GridDimensions dimensions = {0, 0};
    int ch;
    int current_line_cols = 0;

    while ((ch = getc(fptr)) != EOF) {
        if (ch == '\n') {
            if (dimensions.rows == 0) {
                dimensions.cols = current_line_cols;
            }
            dimensions.rows++;
            current_line_cols = 0;
        } else if (ch != '\r') {
            if (dimensions.rows == 0) {
                dimensions.cols++;
            }
            current_line_cols++;
        }
    }

    if (current_line_cols > 0) {
        if (dimensions.rows == 0) {
            dimensions.cols = current_line_cols;
        }
        dimensions.rows++;
    }

    return dimensions;
}

static int calculate_squares(int row_count, int col_count,
                             const char rows[row_count][col_count])
{
    int squares = 0;
    int corner1[2] = {0,0}; //top left corner
    int corner2[2] = {0,0}; //bottom left corner
    int side = 0;
    //cycle through all points -1 since a square must be at least 2x2
    for (int y1 = 0; y1 < row_count - 1; y1++) {
        for (int x1 = 0; x1 < col_count - 1; x1++) {
            char c1 = rows[y1][x1];
            //corner1 found
            if (c1 == '#'){
                corner1[0] = y1;
                corner1[1] = x1; 
                for (int x2 = x1+1; x2<col_count; x2++){
                    char c2 = rows[y1][x2];
                    if (c2 == '#'){
                        //the top right corner is found 
                        side = x2-x1;
                        //check if the square doesnt already excede
                        //the ammount of rows when looking for lower left corner
                        if(y1 + side < row_count){ 
                            corner2[0] = y1+side;
                            //if lower left corner also found
                            if(rows[corner2[0]][x1] == '#'){
                                corner2[1]=x1;
                                //lower right corner found
                                if(rows[corner2[0]][corner2[1]+side]=='#'){
                                    squares++; //count 1 square
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return squares;
}

static int populate_grid(FILE *fptr, int row_count, int col_count,
                         char grid[row_count][col_count])
{
    int ch;

    for (int y = 0; y < row_count; y++) {
        for (int x = 0; x < col_count; x++) {
            do {
                ch = fgetc(fptr);
            } while (ch == '\n' || ch == '\r');

            if (ch == EOF) {
                return 0;
            }

            grid[y][x] = (char)ch;
        }
    }

    return 1;
}

int main(void)
{
    assert(calculate_squares(4, 4, two_squares_4x4) == 2);
    assert(calculate_squares(5, 5, two_squares_5x5) == 2);
    assert(calculate_squares(7, 7, two_squares_7x7) == 2);
    assert(calculate_squares(5, 5, two_squares_mixed_5x5) == 2);
    assert(calculate_squares(5, 5, five_squares_5x5) == 5);
    assert(calculate_squares(5, 5, thirty_squares_5x5) == 30);

    puts("All tests passed.");

    FILE *fptr = fopen("../../data/2026/day03_input.txt", "r");
    
    if (fptr == NULL) {
        perror("Failed to open file\n");
        return 1;
    }
    
    GridDimensions dimensions = get_grid_dimensions(fptr);

    printf("Grid dimensions = %d rows x %d columns\n",
           dimensions.rows, dimensions.cols);

    char (*grid)[dimensions.cols] =
        malloc((size_t)dimensions.rows * sizeof *grid);
    if (grid == NULL) {
        fprintf(stderr, "Failed to allocate grid.\n");
        fclose(fptr);
        return 1;
    }

    rewind(fptr);

    populate_grid(fptr,dimensions.rows,dimensions.cols,grid);
    printf("number of square = %d\n", calculate_squares(dimensions.rows,dimensions.cols,grid));

    free(grid);
    fclose(fptr);
    return 0;
}