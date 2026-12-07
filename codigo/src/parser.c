#include <stdio.h>
#include <parser.h>

void parser(char *caminho){
    
    FILE* fptr;

    fptr = fopen(caminho, "r");

    if(fptr == NULL){
        printf("O arquivo não foi aberto!\n");
    }
}