#include <stdio.h>

void string_reverse_inplace(char *s){
    int i = 0;
    int j = 0;
    int end = 0;
    do{
        if(*(s+i) != '\0'){     //find length of *s
            i++;
        }       
    }while(*(s+i) != '\0');
    end = i;        //with '\0' since array starts at 0
    i--;            //step down from '\0'
    while(i >= end/2){
        char help = *(s+j);     //save left char
        s[j++] = s[i];          //swap array 2 chars at a time
        s[i--] = help;          
    }
    for(int q = 0;q < end; q++){
        printf("%c", *(s+q));
    }
    printf("\n");
}

int main(int argc, char* argv[]){

    if(argc > 1){
        string_reverse_inplace(argv[1]);
    }
    else
    {
        char message[] = ".llew sa tnemugra dnoces eht morf daer nac margorp sihT .wtB !ti daer yllautca nac I woN !esrever ni noitcnuf ot dessap saw sihT";
        string_reverse_inplace(message);
    }
    return 0;
}
