#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISPLAY_VALUE 9999

typedef enum {
    APPEND_DIGIT,
    MULTIPLY,
    DIVIDE,
    REPLACE_DIGIT,
    OCTAL,
    BACKSPACE
} ButtonType;

typedef struct {
    ButtonType type;
    int a;
    int b;
} Button;

static int append_digit(int value, int digit)
{
    if (value == 0) {
        return digit;
    }

    return value * 10 + digit;
}

static int multiply_value(int value, int factor)
{
    return value * factor;
}

static int divide_value(int value, int divisor)
{
    if (divisor == 0) {
        fprintf(stderr, "Cannot divide by zero.\n");
        exit(EXIT_FAILURE);
    }

    return value / divisor;
}

static int replace_digit(int value, int from_digit, int to_digit)
{
    if (value == 0) {
        return from_digit == 0 ? to_digit : value;
    }

    int result = 0;
    int place = 1;

    while (value > 0) {
        int digit = value % 10;
        if (digit == from_digit) {
            digit = to_digit;
        }

        result += digit * place;
        place *= 10;
        value /= 10;
    }

    return result;
}

static int convert_to_octal_digits(int value)
{
    if (value == 0) {
        return 0;
    }

    int octal_digits = 0;
    int place = 1;

    while (value > 0) {
        octal_digits += (value % 8) * place;
        place *= 10;
        value /= 8;
    }

    return octal_digits;
}

static int backspace(int value)
{
    if (value < 10) {
        return 0;
    }

    return value / 10;
}

static int press_button(int value, Button button)
{
    switch (button.type) {
    case APPEND_DIGIT:
        return append_digit(value, button.a);
    case MULTIPLY:
        return multiply_value(value, button.a);
    case DIVIDE:
        return divide_value(value, button.a);
    case REPLACE_DIGIT:
        return replace_digit(value, button.a, button.b);
    case OCTAL:
        return convert_to_octal_digits(value);
    case BACKSPACE:
        return backspace(value);
    }

    fprintf(stderr, "Unknown button type.\n");
    exit(EXIT_FAILURE);
}

static int press_sequence(int value, const Button buttons[],
                          const int button_indexes[], int press_count)
{
    for (int i = 0; i < press_count; i++) {
        value = press_button(value, buttons[button_indexes[i]]);
    }

    return value;
}

static void add_unique_number(int numbers[], int *number_count, int value)
{
    for (int i = 0; i < *number_count; i++) {
        if (numbers[i] == value) {
            return;
        }
    }

    numbers[*number_count] = value;
    (*number_count)++;
}

static long long sum_reachable_numbers(const Button buttons[],
                                       int button_count)
{
    int number_capacity = 1 + button_count + button_count * button_count +
                          button_count * button_count * button_count;
    int numbers[number_capacity];
    int number_count = 0;
    add_unique_number(numbers, &number_count, 0);

    for (int first = 0; first < button_count; first++) {
        add_unique_number(numbers, &number_count,
                          press_button(0, buttons[first]));
    }

    for (int first = 0; first < button_count; first++) {
        for (int second = 0; second < button_count; second++) {
            int value = press_button(0, buttons[first]);
            value = press_button(value, buttons[second]);
            add_unique_number(numbers, &number_count, value);
        }
    }

    for (int first = 0; first < button_count; first++) {
        for (int second = 0; second < button_count; second++) {
            for (int third = 0; third < button_count; third++) {
                int value = press_button(0, buttons[first]);
                value = press_button(value, buttons[second]);
                value = press_button(value, buttons[third]);
                add_unique_number(numbers, &number_count, value);
            }
        }
    }

    long long total = 0;
    for (int i = 0; i < number_count; i++) {
        total += numbers[i];
    }

    return total;
}

static int press_button_part_two(int value, Button button)
{
    int next_value = press_button(value, button);
    if (next_value > MAX_DISPLAY_VALUE) {
        return value;
    }

    return next_value;
}

static long long sum_all_reachable_numbers(const Button buttons[],
                                           int button_count)
{
    int visited[MAX_DISPLAY_VALUE + 1] = {0};
    int queue[MAX_DISPLAY_VALUE + 1];
    int queue_start = 0;
    int queue_end = 0;
    visited[0] = 1;
    queue[queue_end++] = 0;

    while (queue_start < queue_end) {
        int value = queue[queue_start++];

        for (int i = 0; i < button_count; i++) {
            int next_value = press_button_part_two(value, buttons[i]);
            if (!visited[next_value]) {
                visited[next_value] = 1;
                queue[queue_end++] = next_value;
            }
        }
    }

    long long total = 0;
    for (int value = 0; value <= MAX_DISPLAY_VALUE; value++) {
        if (visited[value]) {
            total += value;
        }
    }

    return total;
}

static void test_buttons(void)
{
    assert(append_digit(0, 3) == 3);
    assert(append_digit(3, 3) == 33);
    assert(multiply_value(123, 11) == 1353);
    assert(divide_value(118, 7) == 16);
    assert(replace_digit(101, 1, 8) == 808);
    assert(replace_digit(0, 0, 8) == 8);
    assert(convert_to_octal_digits(123) == 173);
    assert(convert_to_octal_digits(173) == 255);
    assert(backspace(26) == 2);
    assert(backspace(2) == 0);
    assert(backspace(0) == 0);

    const Button example_buttons[] = {
        {APPEND_DIGIT, 9, 0},
        {MULTIPLY, 9, 0},
        {DIVIDE, 2, 0},
        {REPLACE_DIGIT, 1, 9},
        {OCTAL, 0, 0},
        {BACKSPACE, 0, 0}
    };

    const int make_1[] = {0, 4, 5};
    const int make_2[] = {0, 2, 2};
    const int make_11[] = {0, 4};
    assert(press_sequence(0, example_buttons, make_1, 3) == 1);
    assert(press_sequence(0, example_buttons, make_2, 3) == 2);
    assert(press_sequence(0, example_buttons, make_11, 2) == 11);
    assert(sum_reachable_numbers(example_buttons, 6) == 4268);
    assert(sum_all_reachable_numbers(example_buttons, 6) == 35332647);

    puts("All button tests passed.");
}

int main(void)
{
    test_buttons();

    const Button input_buttons[] = {
        {REPLACE_DIGIT, 0, 7},
        {DIVIDE, 2, 0},
        {APPEND_DIGIT, 1, 0},
        {MULTIPLY, 8, 0},
        {REPLACE_DIGIT, 1, 9},
        {OCTAL, 0, 0},
        {MULTIPLY, 7, 0},
        {BACKSPACE, 0, 0},
        {APPEND_DIGIT, 3, 0}
    };

    int button_count = (int)(sizeof input_buttons / sizeof input_buttons[0]);
    printf("Loaded %d buttons.\n", button_count);
    printf("Part 1 sum of reachable numbers = %lld\n",
           sum_reachable_numbers(input_buttons, button_count));
    printf("Part 2 sum of reachable numbers = %lld\n",
           sum_all_reachable_numbers(input_buttons, button_count));
    return 0;
}