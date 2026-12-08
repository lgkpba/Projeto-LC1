#include <stdio.h>
#include <parser.h>

#define MAXLINHA (1 << 16)

int parser(char *caminho){
    
    FILE* fptr;

    fptr = fopen(caminho, "r");

    if(fptr == NULL){
        return(0);
        printf("O arquivo não foi aberto!\n");
    }
}