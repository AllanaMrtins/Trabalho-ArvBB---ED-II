#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct cidades{
  char CEP[9];
  char Cidade[50];
  char Estado[3];
  char Rua[100];
  char Bairro[50];
};

struct ArvBBCi{
  struct cidades info;
  struct ArvBBCi *Esq, *Dir;
};

struct endereco{
  char CEP[9];
  char Cidade[50];
  char Estado[3];
  char Rua[100];
  char Bairro[50];
  int numero;
};

struct cliente{
  char CPF[12];
  char Nome[100];
  int AnoNascimento;
  int Fone;
  char Gereno[50];
};

struct ArvBBCli{
  struct cliente info;
  struct ArvBBCli *Esq, *Dir;
};
