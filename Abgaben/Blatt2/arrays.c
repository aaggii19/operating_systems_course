#include<stdio.h>

#define N 5
#define M 6

int firstOutput(const int array[N][M]){
    printf("\n");
    for(int i = 0; i < N; i++){
        for (int j = 0; j < M; j++)
        {
            printf("%d ",array[i][j]);
        }
        
    }
    printf("\n\n");
    return 0;
}

int secondOutput(const int array[N][M]){
    for(int i = 0; i < M; i++){
        for (int j = 0; j < N; j++)
        {
            printf("%d ",array[j][i]);   
        }
        
    }
    printf("\n\n");
    return 0;
}

int thirdOutput(const int array[N][M]){
    int i = 0;
    int j = 0;
    for(;i < N;){
        if (j < N)
        {
            printf("%d ", array[i][j]);
            j++;
        }
        else
        {
            printf("%d ", array[i][j]);
            j = 0;
            i++;
        }
    }
    printf("\n\n");
    return 0;
}


int main(){
    const int array[N][M] =
    {
        {1,2,3,4,5,6},
        {7,8,9,10,11,12},
        {13,14,15,16,17,18},
        {19,20,21,22,23,24},
        {25,26,27,28,29,30}
    };
    firstOutput(array);
    secondOutput(array);
    thirdOutput(array);
    return 0;
}