#include "arvore_binaria_busca.h"

void lerDocumento(char *documento, int tamanho){

    char entrada[100];
    int valido;
    int i;


    do{
        valido = 1;

        scanf("%s", entrada);

        for (i = 0; entrada[i] != '\0'; i++){
            if (!isdigit(entrada[i])){
                valido = 0;
                break;
            }
        }

        if (strlen(entrada) != (size_t)tamanho)
            valido = 0;

        if (!valido)
            printf("Valor invalido! Digite novamente: ");

    } while (!valido);

    strcpy(documento, entrada);
}

ArvBB *criarNO(int chave, int tipo, void *dado){
    ArvBB *novo = (ArvBB *)malloc(sizeof(ArvBB));
    if (novo != NULL)
    {
        novo->info.chave = chave;
        novo->info.tipo = tipo;

        if(tipo == 1)
            novo->info.dado.cliente = *(Cliente *)dado;
        else
            novo->info.dado.cidade = *(Cidades *)dado;
        
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
    
}

int inserirArvBB(ArvBB **raiz, int chave, int tipo, void *dado){

    int resultado = 0;

    if (*raiz == NULL){
        *raiz = criarNO(chave, tipo, dado);
        resultado = (*raiz != NULL);
 
    }
    else if (chave < (*raiz)->info.chave)
        resultado = inserirArvBB(&(*raiz)->esq, chave, tipo, dado);

    else if (chave > (*raiz)->info.chave)
        resultado = inserirArvBB(&(*raiz)->dir, chave, tipo, dado);

    return resultado;
}


ArvBB *buscarArvBB(ArvBB *raiz, int chave){

    ArvBB *resultado = NULL;

    if (raiz != NULL){
    
        if (chave == raiz->info.chave)
            resultado = raiz;

        else if (chave < raiz->info.chave)
            resultado = buscarArvBB(raiz->esq, chave);

        else resultado = buscarArvBB(raiz->dir, chave);
    }

    return resultado;
}


int removerArvBB(ArvBB **raiz, int chave){

    int resultado = 0;
    ArvBB *aux;
    ArvBB *pai;

    if (*raiz != NULL){
   
        if (chave < (*raiz)->info.chave)
            resultado = removerArvBB(&(*raiz)->esq, chave);

        else if (chave > (*raiz)->info.chave)
            resultado = removerArvBB(&(*raiz)->dir, chave);

        else{
        
            if ((*raiz)->esq == NULL && (*raiz)->dir == NULL){
                free(*raiz);
                *raiz = NULL;
            }

            else if ((*raiz)->esq == NULL){
                aux = *raiz;
                *raiz = (*raiz)->dir;
                free(aux);
            }

            else if ((*raiz)->dir == NULL){
                aux = *raiz;
                *raiz = (*raiz)->esq;
                free(aux);
            }

            else{
                pai = *raiz;
                aux = (*raiz)->dir;

                while (aux->esq != NULL){
                    pai = aux;
                    aux = aux->esq;
                }

                (*raiz)->info = aux->info;

                if (pai == *raiz)
                    pai->dir = aux->dir;

                else pai->esq = aux->dir;

                free(aux);
            }

            resultado = 1;
        }
    }

    return resultado;
}



void exibirArvBB(ArvBB *raiz, int tipo){

    if (raiz != NULL){
        exibirArvBB(raiz->esq, tipo);

        if (raiz->info.tipo == tipo){
            if (tipo == 1)
                exibirCliente(raiz->info.dado.cliente);

            else exibirCidade(raiz->info.dado.cidade);
            
        }

        exibirArvBB(raiz->dir, tipo);
    }
}


void liberarArvBB(ArvBB **raiz){
    if (*raiz != NULL){
        liberarArvBB(&(*raiz)->esq);
        liberarArvBB(&(*raiz)->dir);

        free(*raiz);
        *raiz = NULL;
    }
}


void exibirCliente(Cliente cliente){
    printf("\nCPF: %s", cliente.CPF);
    printf("\nNome: %s", cliente.Nome);
    printf("\nAno de nascimento: %d", cliente.AnoNascimento);
    printf("\nTelefone: %s", cliente.Fone);
    printf("\nGenero: %s", cliente.Genero);
    printf("\nCEP: %s\n", cliente.End.CEP);
}


void exibirCidade(Cidades cidade){
    printf("\nCEP: %s", cidade.CEP);
    printf("\nCidade: %s", cidade.Cidade);
    printf("\nEstado: %s", cidade.Estado);
    printf("\nRua: %s", cidade.Rua);
    printf("\nBairro: %s\n", cidade.Bairro);
}


int buscarComPassos(ArvBB *raiz, int chave, int *passos){

    int encontrado = 0;

    *passos = 0;

    while (raiz != NULL && encontrado == 0){
        (*passos)++;

        if (chave == raiz->info.chave)
            encontrado = 1;

        else if (chave < raiz->info.chave)
            raiz = raiz->esq;

        else raiz = raiz->dir;

    }

    return encontrado;
}


void gerarCPFs(int cpfs[]){
    int i;

    for (i = 0; i < 100; i++){
        cpfs[i] = 100000000 + i;
    }
}


void inserirCPFs(ArvBB **raiz, int cpfs[]){
    int i;
    Cliente cliente;

    for (i = 0; i < 100; i++){
        sprintf(cliente.CPF, "%011d", cpfs[i]);
        inserirArvBB(raiz, cpfs[i], 1, &cliente);
    }
}


void realizarBuscas(ArvBB *raiz, int cpfs[]){
    int i;
    int passos;

    for (i = 0; i < 10; i++) {
        buscarComPassos(raiz, cpfs[i], &passos);

        printf("CPF %011d -> %d passos\n", cpfs[i], passos);
    }
}


void inverterCPFs(int cpfs[]){
    int i;
    int aux;

    for (i = 0; i < 50; i++){
        aux = cpfs[i];
        cpfs[i] = cpfs[99 - i];
        cpfs[99 - i] = aux;
    }
}


void embaralharCPFs(int cpfs[]){
    int i;
    int j;
    int aux;

    for (i = 99; i > 0; i--){
        j = rand() % (i + 1);

        aux = cpfs[i];
        cpfs[i] = cpfs[j];
        cpfs[j] = aux;
    }
}

void rodarexperimentoCPFs(){

    int  cpfs[100];
    ArvBB *raiz = NULL;

    gerarCPFs(cpfs);

    printf("\n    Experimento - Ordem crescente       \n");

    inserirCPFs(&raiz, cpfs);
    realizarBuscas(raiz, cpfs);

    liberarArvBB(&raiz);

    inverterCPFs(cpfs);

    printf("\n   Experimento - descreste             \n");

    inserirCPFs(&raiz, cpfs);
    realizarBuscas(raiz, cpfs);

    liberarArvBB(&raiz);

    embaralharCPFs(cpfs);

    printf("\n   Experimento - Ordem embaralhada     \n");

    inserirCPFs(&raiz, cpfs);
    realizarBuscas(raiz, cpfs);

    liberarArvBB(&raiz);
}