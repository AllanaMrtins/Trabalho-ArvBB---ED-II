#ifndef ARVORE_BINARIA_BUSCA
#define ARVORE_BINARIA_BUSCA

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>


typedef struct ArvBB ArvBB;

typedef struct {
    char CEP[9];
    char Cidade[50];
    char Estado[50];
    char Rua[100];
    char Bairro[50];
} Cidades;

typedef struct {
    char CEP[9];
    char Cidade[50];
    char Estado[3];
    char Rua[100];
    char Bairro[50];
    int nro;
} Endereco;

typedef struct {
    char CPF[12];
    char Nome[100];
    int AnoNascimento;
    char Fone[20];
    char Genero[50];
    Endereco End;
} Cliente;

typedef union {
    Cliente cliente;
    Cidades cidade;
} Dado;

typedef struct {
    int chave;
    int tipo;

    Dado dado;

} Info;

struct ArvBB {

    Info info;
    struct ArvBB *esq;
    struct ArvBB *dir;
};



void lerDocumento(char *documento, int tamanho);

ArvBB *criarNO(int chave, int tipo, void *dado);

int inserirArvBB(ArvBB **raiz, int chave, int tipo, void *dado);

ArvBB *buscarArvBB(ArvBB *raiz, int chave);

int removerArvBB(ArvBB **raiz, int chave);

void exibirArvBB(ArvBB *raiz, int tipo);

void liberarArvBB(ArvBB **raiz);

void exibirCliente(Cliente cliente);

void exibirCidade(Cidades cidade);

int buscarComPassos(ArvBB *raiz, int chave, int *passos);

void gerarCPFs(int cpfs[]);

void inserirCPFs(ArvBB **raiz, int cpfs[]);

void realizarBuscas(ArvBB *raiz, int cpfs[]);

void inverterCPFs(int cpfs[]);

void embaralharCPFs(int cpfs[]);

void gerarOrdemMeioAleatoria(int origem[], int destino[]);

void buscarCPFNaoCadastrado(ArvBB *raiz, int cpf);

void rodarexperimentoCPFs();

#endif