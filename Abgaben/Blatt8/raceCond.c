#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

const int n = 500000;
int total_count;
sem_t semaphore;
int activeSemaphores = 0;
int cycles = 100;

void *total(void *arg){
    int count = 0;
    for(;count < n; ++count){
        if(activeSemaphores)
            sem_wait(&semaphore);
        if(count % 2)
            --total_count;
        else
            ++total_count;
        if(activeSemaphores)
            sem_post(&semaphore);
    }   
    return NULL;
}

void output(char* parallelism, char* semaphores, int cycles){
    printf("Total count after %i cycles with %s parallelism and %s semaphores is %i\n", cycles, parallelism, semaphores, total_count);
}

int main(int argc, char* argv[]){   //First argument specifies parallelism, second specifies active semaphores
                                    //for parallelism on input first argument as 1 or any number but 0
                                    //for active semaphores input second argument as 1 or any number but 0
    int parallel = 0;
    if(argc >= 2){
        parallel = atoi(argv[1]);
    }
    if(argc >= 3){
        activeSemaphores = atoi(argv[2]);
    }
    if(argc >= 4){
        cycles = atoi(argv[3]);
    }
    for(int i = 0; i < cycles; i++){
        if(parallel){
            pthread_t t1,t2;               //every cycles lets 2 threads run on total()
            sem_init(&semaphore, 0, 1);

            if(pthread_create(&t1, NULL, total, NULL)){
                fprintf(stderr, "Error creating thread 1\n");
                return 1;
            }
            if(pthread_create(&t2, NULL, total, NULL)){
                fprintf(stderr, "Error creating thread 2\n");
                return 1;
            }
            if(pthread_join(t1, NULL)){
                fprintf(stderr, "Error joining thread\n");
                return 2;
            }
            if(pthread_join(t2, NULL)){
                fprintf(stderr, "Error joining thread\n");
                return 2;
            }

            sem_destroy(&semaphore);
        }
        else
        {
            total(NULL);
        }
    }

    char enabled[] = "enabled";
    char disabled[] = "disabled";
    if(parallel != 0)
        if(activeSemaphores != 0)
            output(enabled, enabled, cycles);
        else
            output(enabled, disabled, cycles);
    else
        output(disabled, disabled, cycles);
    
    if(argc == 1)
        printf("Note: first argument enables parallelism with any number but 0, the second argument enables semaphores with any number but 0 and the third argument specifies the amount of cycles.\n");
        printf("Default ist 0 0 100 for purely sequential execution.\n");

    return 0;
}
