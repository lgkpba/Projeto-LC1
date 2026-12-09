#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXVAR 20
#define MAXNOME 32
#define MAXLINHA (1<<16)

// erros
static void erro(const char *msg){

    fprintf(stderr, "erro: %s\n", msg);
    exit(1);
}

// variáveis
static char nomes[MAXVAR][MAXNOME];
static int nvars = 0;

static int indice_var(const char *nome){

    for (int i = 0; i < nvars; i++){
        if (strcmp(nomes[i], nome) == 0) return i;
    }
    if (nvars == MAXVAR) erro("variáveis demais");
    strcpy(nomes[nvars], nome);
    return nvars++;
}

// árvore sintática e parser
typedef enum {VAR, NOT, AND, OR, IMP, IFF} Tipo;

typedef struct No{
    Tipo tipo;
    int var;
    struct No *esq, *dir;
} No;

static const char *pos; //posição atual na entrada

static No *novo(Tipo t, int var, No *e, No *d){

    No *n = malloc(sizeof *n);
    if(!n) erro("sem memória");
    n->tipo = t;
    n->var = var;
    n->esq = e;
    n->dir = d;
    return n;
}

static void espaco(void){
    while (isspace((unsigned char)*pos)) pos++;
}

static No *parse(void){

    espaco();

    if (*pos == '~'){
        pos++;
        No *f = parse();
        return novo(NOT, 0, f, NULL);
    }

    if (*pos == '('){
        pos++;
        No *e = parse();
        espaco();

        Tipo op;
        if (*pos == '&'){
            op = AND;
            pos++;
        }
        else if (*pos == '|'){
            op = OR;
            pos++;
        }
        else if (strncmp(pos, "<->", 3) == 0){
            op = IFF;
            pos += 3;
        }
        else if (strncmp(pos, "->", 2) == 0){
            op = IMP;
            pos += 2;
        }
        else{
            erro("operador esperado");
            return NULL;
        }

        No *d = parse();
        espaco();
        if (*pos != ')') erro("')' esperado");
        pos++;
        return novo(op, 0, e, d);
    }

    if (islower((unsigned char)*pos)) {
        char nome[MAXNOME];
        int k = 0;
        nome[k++] = *pos++;
        while (isdigit((unsigned char)*pos)){
            if (k >= MAXNOME - 1) erro("nome da variável muito longo");
            nome[k++] = *pos++;
        }
        nome[k] = '\0';
        return novo(VAR, indice_var(nome), NULL, NULL);
    }

    erro("simbolo inesperado na fórmula");
    return NULL;
}

/// avalia a fórmula
static int avalia(const No *n, unsigned m){

    switch (n->tipo){
        case VAR: return (m >> n->var) & 1;
        case NOT: return !avalia(n->esq, m);
        case AND: return avalia(n->esq, m)  && avalia(n->dir, m);
        case OR:  return avalia(n->esq, m)  || avalia(n->dir, m);
        case IMP: return !avalia(n->esq, m) || avalia(n->dir, m);
        case IFF: return avalia(n->esq, m)  == avalia(n->dir, m);
    }
    return 0;
}

// mapa de Karnaugh
typedef struct{
    unsigned val; // valores dos bits fixos
    unsigned dc;  // don't care
} Grupo;

static int grupo_valido(const unsigned char *f, unsigned val, unsigned dc){

    unsigned s = 0;
    do{
        if(!f[val | s]) return 0;
        s = (s - dc) & dc;
    } while (s != 0);
    return 1;
}

static void marca_coberto(unsigned char *coberto, unsigned val, unsigned dc){
    unsigned s = 0;
    do{
        coberto[val | s] = 1;
        s = (s - dc) & dc;
    } while (s != 0);
}

//imprime a saída
static int conta_bits(unsigned x){

    int c = 0;
    for (; x; x &= x - 1) c++;
    return c;
}

static void imprime_termo(const Grupo *g, int n){

    int lits = n - conta_bits(g->dc);
    for (int k = 1; k < lits; k++) putchar('(');
    int primeiro = 1;
    for (int i = 0; i < n; i++){
        if ((g->dc >> i) & 1) continue;
        if (!primeiro) fputs(" & ", stdout);
        printf("%s%s", ((g->val >> i) & 1) ? "" : "~", nomes[1]);
        if (!primeiro) putchar(')');
        primeiro = 0;
    }
}

static void imprime_fnd(const Grupo *gs, int ng, int n){

    // contradição
    if (ng == 0){
        printf("(%s & ~%s)\n", nomes[0], nomes[0]);
        return;
    }

    //tautologia
    if (gs[0].dc == (1u << n) - 1){
        printf("(%s | ~%s)\n", nomes[0], nomes[0]);
        return;
    }

    for (int k = 1; k < ng; k++) putchar('(');
    for (int j = 0; j < ng; j++){
        if (j > 0) fputs(" | ", stdout);
        imprime_termo(&gs[j], n);
        if (j > 0) putchar(')');
    }
    putchar('\n');
}

int main(int argc, char **argv){

    if (argc < 2) {
        fprintf(stderr, "uso: %s arquivo\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) erro("não foi possível abrir o arquivo de entrada");
    static char linha[MAXLINHA];
    if (!fgets(linha, sizeof linha, fp)) erro("arquivo de entrada vazio");
    fclose(fp);
    
    pos = linha;
    No *raiz = parse();
    espaco();

    // tabela verdade
    unsigned total = 1u << nvars;
    unsigned char *f = malloc(total);
    unsigned char *coberto = calloc(total, 1);
    Grupo *gs = malloc(sizeof(Grupo) * total);
    if (!f || !coberto || !gs) erro("sem memória");
    for (unsigned m = 0; m < total; m++){
        f[m] = (unsigned char)avalia(raiz, m);
    }

    //agrupamento
    int ng = 0;
    for (unsigned m = 0; m < total; m++){
        if (!f[m] || coberto[m]) continue;
        unsigned val = m, dc = 0;
        for (int i= 0; i < nvars; i++){
            unsigned bit = 1u << i;
            unsigned v2 = val & ~bit, d2 = dc | bit;
            if (grupo_valido(f, v2, d2)){
                val = v2;
                dc = d2;
            }
        }
        marca_coberto(coberto, val, dc);
        gs[ng].val = val;
        gs[ng].dc = dc;
        ng++;
    }

    // imprimir o resultado
    imprime_fnd(gs, ng, nvars);
    return 0;
}