#include <stdio.h>

int main(int argc, char* argv[]){   //gemäss C11 Standard

    if(argc != 2){
        printf("Error: expected exactly 2 arguments!\n");
    }
    else{
        int count = 0;
        for(int i = 0;argv[1][i] != '\0'; i++){
            char foo = argv[1][i];
            if(foo == 'a' || foo == 'e' || foo == 'i' || foo == 'o' || foo == 'u' || foo == 'A' || foo == 'E' || foo == 'I' || foo == 'O' || foo == 'U'){
                count++;
            }
        }

        printf("%d\n", count);
    }
    return 0;
}