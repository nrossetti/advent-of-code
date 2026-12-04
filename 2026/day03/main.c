#include <assert.h>
#include <stdio.h>

static const char *const two_squares_4x4[] = {
    "#..#",
    ".##.",
    ".##.",
    "#..#"
};

static const char *const two_squares_5x5[] = {
    "#...#",
    ".....",
    "..#.#",
    ".....",
    "#.#.#"
};

static const char *const two_squares_7x7[] = {
    "#...#..",
    ".......",
    "..#...#",
    ".......",
    "#...#..",
    ".......",
    "..#...#"
};

static const char *const two_squares_mixed_5x5[] = {
    ".##..",
    ".##.#",
    ".....",
    "#.##.",
    "..##."
};

static const char *const five_squares_5x5[] = {
    "#.#.#",
    ".....",
    "#.#.#",
    ".....",
    "#.#.#"
};

static const char *const thirty_squares_5x5[] = {
    "#####",
    "#####",
    "#####",
    "#####",
    "#####"
};

static int calculate_squares(const char *const *rows, int row_count, int col_count)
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

int main(void)
{
    assert(calculate_squares(two_squares_4x4, 4, 4) == 2);
    assert(calculate_squares(two_squares_5x5, 5, 5) == 2);
    assert(calculate_squares(two_squares_7x7, 7, 7) == 2);
    assert(calculate_squares(two_squares_mixed_5x5, 5, 5) == 2);
    assert(calculate_squares(five_squares_5x5, 5, 5) == 5);
    assert(calculate_squares(thirty_squares_5x5, 5, 5) == 30);

    puts("All tests passed.");
    return 0;
}