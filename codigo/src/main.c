#include <stdio.h>
#include <parser.h>

int main(int argc, char *argv[]){

    if (argc > 1){
        parser(argv[1]);
    }

    else {
        printf("Insira o caminho dos arquvivos de teste!\n");
    }

    return 0;
}