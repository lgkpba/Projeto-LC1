#include <stdio.h>
#include <parser.h>

int main(int argc, char *argv[]){

    if (argc > 1){
        parser(argv[1]);
    }

    return 0;
}