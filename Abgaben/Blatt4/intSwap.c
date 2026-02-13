#include <stdio.h>

void swap(int *x, int *y) 
{
  if (x != y)
  {
    *x ^= *y;       //durch 3-maliges anwenden von XOR wird geswappt, 2-mal auf x und einmal auf y
    *y ^= *x;
    *x ^= *y;
  }
}

int main(int argc, char* argv[]){
    int a = 12;
    int b = 10;

    swap(&a,&b);
    printf("In a steht %i und in b steht %i.\n",a,b);
}

