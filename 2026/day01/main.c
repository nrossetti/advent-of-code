#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define max_unique 500 //static defined max buffer size this is how many unique ids we can handle

int main(void)
{   
    FILE *fptr = fopen("../../data/2026/day01_input.txt", "r");
    //FILE *fptr = fopen("../../data/2026/day01_sample.txt", "r");
    
    //open file
    if (fptr == NULL) {
        perror("Error reading file");
        return 1;    
    }
    
    char line[256];
    int line_id; 
    int unique_count = 0;
    int counts[max_unique][2] = {0};//2d array[id][count]

    //for each non null nine in the file
    while (fgets(line, sizeof(line), fptr)) {
        bool match = 0;
        line_id = atoi(line); //convert the char array to int

        //for each newly encountered id increment its ocunt
        for(int i = 0; i<unique_count; i++) {
            if(counts[i][0]==line_id){
                counts[i][1]++;
                match = 1;
                break;
            }
        }
        if(!match){ //if we didnt match save the number to the next open slot in our count array and increment its count
            counts[unique_count][0] = line_id;
            counts[unique_count][1]++; 
            unique_count++;
        }
    }
    
    //printing the counts 
    for(int i = 0; i<unique_count; i++) { 
        printf("%d, %d\n", counts[i][0], counts[i][1]);
    }

    int top3 [3][2] = {0};
    //store the 3 ids with highest counts in decending order
    for(int i = 0; i<unique_count; i++) {
        for(int p = 0; p<3; p++){
            if (counts[i][1] > top3[p][1]){
                //when we find a larger count , shifts smaller counts down 
                for (int j = 2; j > p; j--) {
                    top3[j][0] = top3[j - 1][0];
                    top3[j][1] = top3[j - 1][1];
                }
                top3[p][1]=counts[i][1];
                top3[p][0]=counts[i][0];
                break;
            }
        }
    }

    int bot3[3][2] = {
        {0, INT_MAX},
        {0, INT_MAX},
        {0, INT_MAX}
    };
    //store the 3 ids with lowest counts in decending order
    for(int i = 0; i<unique_count; i++) {
        for(int p = 0; p<3; p++){
            if (counts[i][1] < bot3[p][1]){
                //when we find a larger count , shifts smaller counts down 
                for (int j = 2; j > p; j--) {
                    bot3[j][0] = bot3[j - 1][0];
                    bot3[j][1] = bot3[j - 1][1];
                }
                bot3[p][1]=counts[i][1];
                bot3[p][0]=counts[i][0];
                break;
            }
        }
    }

    printf("TOP 3 = %d, %d, %d\n", top3[0][0], top3[1][0],top3[2][0]);
    printf("BOT 3 = %d, %d, %d\n", bot3[0][0], bot3[1][0],bot3[2][0]);
    int total_top = top3[0][0] * top3[1][0] * top3[2][0];
    int total_bot = bot3[0][0] * bot3[1][0] * bot3[2][0];
    printf("ANSWER TOP = %d\n",total_top);
    printf("ANSWER TOP = %d\n",total_bot);
    return 0;

}
