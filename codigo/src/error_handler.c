#include <stdlib.h>
#include <stdio.h>
#include <error_handler.h>

void erro(const char *msg) {
    fprintf(stderr, "erro: %s\n", msg);
    exit(1);
}