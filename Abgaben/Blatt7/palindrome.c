#include <stdio.h>
#include <string.h>

int is_palindrome(char const* s){
    int i = 0;
    int j = strlen(s) -1;
    while(i < j){
        if(s[i] != s[j])
            return 0;
        i++;
        j--;
    }
    return 1;
}

int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        printf("Argument must be a single string. Aborting.");
        return 1;
    }
    int isp = is_palindrome(argv[1]);
    printf("%s, this is %s a palindrome.\n",
            isp ? "Yes" : "No" , isp ? "" : "not");
    
    return 0;
}