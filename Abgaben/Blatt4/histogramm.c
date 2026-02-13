#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define MAX_LENGTH 500

int* countWords(char* message, int* array){     //returns filled int array with word length corresponding to array index
    int count = 0;
    int i = 0;
    do{
        switch (message[i]){
                    case ' ' :
                    case '\t':
                    case '\n':
                        if(count > 16)
                            array[15]++;
                        else{
                            array[count -1]++;
                            count = 0;
                        }
                        break;

                    case '\0':
                        if(count == 0)
                            break;
                        else{
                            if(count > 16)
                                array[15]++;
                            else
                                array[count -1]++;
                            break;
                        }

                    default:
                        if(count > MAX_LENGTH){
                            int err = MAX_LENGTH;
                            printf("Error, at least one word is longer than %i characters!\n", err);
                            exit(1);
                        }
                        count++;
                        break;
                }
    }while(message[i++] != '\0');
    return array;
}

int wordCount(int* array){  //returns the total number of words
    int total = 0;
    for(int i = 0; i < 16; i++){
        total += array[i];
    }
    return total;
}

void printHistogramm(int* array){
    int totalWords = wordCount(array);
    double percentages[17] = {0};
    int savety = totalWords;
    if(totalWords == 0)     //we don't want to divide by 0
        savety = 1;
    for(int i = 0; i <= 16; i++){
        percentages[i] = ((double) array[i]/(double) savety)*100.0; //calculate percentages of word lengths
    }
    printf("word\toccurence\thistogram\nlength\tcount\tpercent\tplot\n");
    for(int i = 0; i < 15; i++){
        char* hist = (char*) malloc(sizeof(char) * WIDTH + 1);
        strcpy(hist, "");
        for(int j = 0; j < array[i] && j < WIDTH; j++){
            strcat(hist, "|");
        }
        printf("%d\t%d\t%.2f%%\t%s\n",i+1,array[i],percentages[i],hist);
        free(hist);
    }
    printf("There are %d words of length >= 16.\n", array[15]);
    printf("There are %d words in total.\n",totalWords);
    
}

void calculateHistogramm(char* message){
    int *counterArray = (int*) calloc(17, sizeof(int)); 
    counterArray = countWords(message, counterArray);
    printHistogramm(counterArray);

    free(counterArray);
}
 
int main(int argc, char* argv[]){
    if(argc == 2)
        calculateHistogramm(argv[1]);
    else
        printf("Please only give one argument after the program call.");
    return 0;
}

