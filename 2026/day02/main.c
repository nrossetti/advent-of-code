#include <stdio.h>
#include <stdlib.h>

#define range 6 //how many different instructions there are 

//roygbivroygbivroygbivroygbivroygbivroygbivroygbivroygbiv
int instruction_count = 0;
int counts[6] = {0};
char program_0[] = "obbvb"; //return 16
char program_1[] = "roygbv"; //return 11
char program_2[] = "vbgyor"; //return 30
char program_3[] = "vvvvvv"; //return 35

int char_to_pos (char c){
    instruction_count++;
    switch (c){
        case 'r': counts[0]++; return 0;
        case 'o': counts[1]++; return 1;
        case 'y': counts[2]++; return 2;
        case 'g': counts[3]++; return 3;
        case 'b': counts[4]++; return 4;
        case 'v': counts[5]++; return 5;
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
    int last_position = 0; //start at red or 0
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


int rearrange(){
    int max_distance = 0;
    int current_position = 0; //start at red or 0
    int last_position = current_position;
    while(instruction_count){
        if(counts[current_position]>0){
            if (last_position == current_position){
                max_distance += range;
            } else {
                max_distance += (current_position - last_position + range) % range;
                last_position = current_position;
            }  
            counts[current_position]--;
            instruction_count--;
        }else{   
            current_position = (current_position + range - 1) % range;
        } 
    }

    return max_distance;
}


int main(void)
{
    //FILE *fptr = fopen("../../data/2026/day02_sample.txt", "r");
    //FILE *fptr = fopen("../../data/2026/day02_sample_part2.txt", "r");
    FILE *fptr = fopen("../../data/2026/day02_input.txt", "r");
    
    if (fptr == NULL) {
        perror("Failed to open file");
        return 1;
    }
    
    int distance = navigate_file(fptr);
    int max_distance = rearrange();
    printf("Distance = %d\n", distance);
    printf("Max Distance = %d\n", max_distance);
    fclose(fptr);

    /*printf("program 0: %d\n", navigate(program_0));
    printf("program 1: %d\n", navigate(program_1));
    printf("program 2: %d\n", navigate(program_2));
    printf("program 3: %d\n", navigate(program_3));*/
}

