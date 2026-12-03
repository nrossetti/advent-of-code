#include <stdio.h>
#include <stdlib.h>

#define program_size 6
#define array_size program_size+1 //null terminator
#define range 6
//roygbivroygbivroygbivroygbivroygbivroygbivroygbivroygbiv


char program_0[array_size] = "obbvb"; //return 16
char program_1[array_size] = "roygbv"; //return 11
char program_2[array_size] = "vbgyor"; //return 30
char program_3[array_size] = "vvvvvv"; //return 35

int char_to_pos (char c){
    switch (c){
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
}

int navigate(char program[]){
    int distance = 0;
    int last_position = 0;
    for(int pos=0; program[pos] != '\0'; pos++){

        int current_position = char_to_pos(program[pos]);

        if (last_position == current_position){
            distance += range;
        } else {
            distance += (current_position - last_position + range) % range;
            last_position = current_position;
        }

    }

    return distance;
}

int navigate_file(FILE *program){
    int distance = 0;
    int last_position = 0;
    int ch;
    while ((ch = fgetc(program)) != EOF) {

        if(ch=='\n')
            return distance;

        int current_position = char_to_pos((char)ch);
        
        if (last_position == current_position){
            distance += range;
        } else {
            distance += (current_position - last_position + range) % range;
            last_position = current_position;
        }
    }
    return distance;
}

int main(void)
{
    //FILE *fptr = fopen("../../data/2026/day02_sample.txt", "r");
    FILE *fptr = fopen("../../data/2026/day02_input.txt", "r");
    
    if (fptr == NULL) {
        perror("Failed to open file");
        return 1;
    }
    
    int distance = navigate_file(fptr);

    printf("Distance = %d\n", distance);

    fclose(fptr);

    /*printf("program 0: %d\n", navigate(program_0));
    printf("program 1: %d\n", navigate(program_1));
    printf("program 2: %d\n", navigate(program_2));
    printf("program 3: %d\n", navigate(program_3));*/
}

