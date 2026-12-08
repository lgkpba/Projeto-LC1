#include <stdio.h>
#include <parser.h>
#include <error_handler.h>

int main(int argc, char *argv[]){

    // retorna um erro se não recebe o caminho dos arquivos 
    if (argc == 1) erro("Insira o caminho dos arquvivos de teste!");
    
    // retorna um erro se o arquivo não puder ser aberto pelo caminho especificado
    const int parser_return = parser(argv[1]);
    if (parser_return == 0) erro("Caminho não encontrado");

    return 0;
}