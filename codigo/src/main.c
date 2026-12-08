#include <stdio.h>
#include <parser.h>
#include <error_handler.h>

int main(int argc, char *argv[]){

    // retorna um erro se não recebe o caminho dos arquivos 
    if (argc == 1) erro("Insira o caminho dos arquvivos de teste!");
    
    const int parser_return = parser(argv[1]);

    return 0;
}