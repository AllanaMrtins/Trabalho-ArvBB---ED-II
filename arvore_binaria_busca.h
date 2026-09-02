#ifndef ARVORE_BINARIA_BUSCA
#define ARVORE_BINARIA_BUSCA

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct cidades {
    char CEP[9];
    char Cidade[50];
    char Estado[3];
    char Rua[100];
    char Bairro[50];
};

typedef struct endereco {
    char CEP[9];
    char Cidade[50];
    char Estado[3];
    char Rua[100];
    char Bairro[50];
    int numero;
} endereco;

struct cliente {
    char CPF[12];
    char Nome[100];
    int AnoNascimento;
    int Fone;
    char Gereno[50];
    endereco End;
};

union dado {
    struct cidades c;
    struct cliente cl;
};

typedef enum {
    CIDADE,
    CLIENTE
} TipoDado;

struct ArvBB {
    union dado info;
    TipoDado tipo;
    char Chave[13];
    struct ArvBB *Esq;
    struct ArvBB *Dir;
};

void inserirArvBB(struct ArvBB **R, struct ArvBB *no);

#endif