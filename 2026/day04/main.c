#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BARCODE_LENGTH 8

static int pattern_matches(const char barcode[], int barcode_length,
                           int pattern_length)
{
    for (int instruction = 0; instruction < pattern_length; instruction++) {
        char known_color = '\0';

        for (int position = instruction; position < barcode_length;
             position += pattern_length) {
            if (barcode[position] == '?') {
                continue;
            }

            if (known_color == '\0') {
                known_color = barcode[position];
            } else if (barcode[position] != known_color) {
                return 0;
            }
        }
    }

    return 1;
}

static int calc_instruction(const char barcode[])
{
    int barcode_length = (int)strlen(barcode);

    for (int pattern_length = 1; pattern_length <= barcode_length;
         pattern_length++) {
        if (pattern_matches(barcode, barcode_length, pattern_length)) {
            return pattern_length;
        }
    }

    return barcode_length;
}

static int calc_file(FILE *fptr)
{
    char barcode[MAX_BARCODE_LENGTH + 2];
    int total = 0;

    while (fgets(barcode, sizeof barcode, fptr) != NULL) {
        int barcode_length = (int)strcspn(barcode, "\r\n");

        if (barcode_length == 0) {
            fprintf(stderr, "Input contains an empty barcode.\n");
            return -1;
        }
        if (barcode_length > MAX_BARCODE_LENGTH) {
            fprintf(stderr, "Barcode exceeds maximum length of %d.\n",
                    MAX_BARCODE_LENGTH);
            return -1;
        }

        barcode[barcode_length] = '\0';
        total += calc_instruction(barcode);
    }

    if (ferror(fptr)) {
        perror("Failed to read input");
        return -1;
    }

    return total;
}

static char *read_combined_barcode(FILE *fptr)
{
    if (fseek(fptr, 0, SEEK_END) != 0) {
        perror("Failed to seek to end of input");
        return NULL;
    }

    long file_size = ftell(fptr);
    if (file_size < 0) {
        perror("Failed to get input size");
        return NULL;
    }

    if (fseek(fptr, 0, SEEK_SET) != 0) {
        perror("Failed to rewind input");
        return NULL;
    }

    char *barcode = malloc((size_t)file_size + 1);
    if (barcode == NULL) {
        fprintf(stderr, "Failed to allocate combined barcode.\n");
        return NULL;
    }

    size_t barcode_length = 0;
    int ch;
    while ((ch = fgetc(fptr)) != EOF) {
        if (ch != '\r' && ch != '\n') {
            barcode[barcode_length++] = (char)ch;
        }
    }

    if (ferror(fptr)) {
        perror("Failed to read combined barcode");
        free(barcode);
        return NULL;
    }

    barcode[barcode_length] = '\0';
    return barcode;
}

static void test_examples(void)
{
    assert(calc_instruction("rgbrgbrgbr") == 3);
    assert(calc_instruction("?rv") == 2);
    assert(calc_instruction("o??v???y") == 5);
    assert(calc_instruction("??bg?v??") == 4);
    assert(calc_instruction("??b?????") == 1);
    assert(calc_instruction("???") == 1);
    assert(calc_instruction("rgrg") == 2);
    assert(calc_instruction("ggr??r?b") == 8);
    assert(calc_instruction(
        "rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r"
    ) == 16);

    puts("All tests passed.");
}

int main(void)
{
    test_examples();

    FILE *fptr = fopen("../../data/2026/day04_input.txt", "r");
    if (fptr == NULL) {
        perror("Failed to open input");
        return 1;
    }

    int total = calc_file(fptr);
    if (total < 0) {
        fclose(fptr);
        return 1;
    }

    char *combined_barcode = read_combined_barcode(fptr);
    if (fclose(fptr) != 0) {
        perror("Failed to close input");
        free(combined_barcode);
        return 1;
    }
    if (combined_barcode == NULL) {
        return 1;
    }

    printf("Part 1 total instructions = %d\n", total);
    printf("Part 2 instructions = %d\n",
           calc_instruction(combined_barcode));
    free(combined_barcode);
    return 0;
}
