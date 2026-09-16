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


void realizarBuscas(ArvBB *raiz, int cpfsBusca[]){
    int i;
    int passos;


    for (i = 0; i < 10; i++) {
        buscarComPassos(raiz, cpfsBusca[i], &passos);

        printf("CPF %011d -> %d passos\n", cpfsBusca[i], passos);
    }
}

void gerarOrdemMeioAleatoria(int origem[], int destino[]){
    int usados[100], pos, aux;

    for (int i = 0; i < 100; i++)
        usados[i] = 0;
    
    destino[0] = origem[50];
    usados[50] = 1;

    for (int i = 1; i < 100; i++)
    {
        do
        {
            pos = rand() % 100;
        } while (usados[pos] == 1);

        destino[i] = origem[pos];
        usados[pos] = 1;

    for (int i = 99; i > 1; i--)
    {
        int j = 1 + rand() % i;
        
        aux = destino[i];
        destino[i] = destino[j];
        destino[j] = aux;
    }
     
    }
}

void buscarCPFNaoCadastrado(ArvBB *raiz, int cpf){
    int passos, encontrado;

    encontrado = buscarComPassos(raiz, cpf, &passos);

    if (encontrado == 0)
        printf("CPF nao cadastrado: %011d -> %d passos\n", cpf, passos);
    else
        printf("CPF encontrado: %011d -> %d passos\n", cpf, passos);
    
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
    int cpfsCrescente[100];
    int cpfsDecrescente[100];
    int cpfsMeioaleatorio[100];
    int cpfsAleatorio[100];
    int cpfsBusca[10];

    int i;
    int cpfNaoCadastrado =  999999999;
    ArvBB *raiz = NULL;

    gerarCPFs(cpfs);
    for ( i = 0; i < 10; i++)
    {
        cpfsBusca[i] = cpfs[i];
    }

    for ( i = 0; i < 100; i++)
    {
        cpfsCrescente[i] = cpfs[i];
    }

    printf("\n    Experimento 1 - Ordem crescente       \n");

    inserirCPFs(&raiz, cpfsCrescente);
    realizarBuscas(raiz, cpfsBusca);

    printf("\nBusca por CPF nao cadastrado:\n");
    buscarCPFNaoCadastrado(raiz, cpfNaoCadastrado);

    liberarArvBB(&raiz);

    

    for ( i = 0; i < 100; i++)
    {
        cpfsDecrescente[i] = cpfs[i];
    }
    inverterCPFs(cpfsDecrescente);
    
    printf("\n   Experimento 2 - descreste             \n");

    inserirCPFs(&raiz, cpfsDecrescente);
    realizarBuscas(raiz, cpfsBusca);

    printf("\nBusca por CPF nao cadastrada:\n");
    buscarCPFNaoCadastrado(raiz, cpfNaoCadastrado);

    liberarArvBB(&raiz);


    gerarOrdemMeioAleatoria(cpfs, cpfsMeioaleatorio);
    printf("\n   Experimento 3 - CPF do meio primeiro + aleatorio    \n");

    inserirCPFs(&raiz, cpfsMeioaleatorio);
    realizarBuscas(raiz, cpfsBusca);
    printf("\nBusca por CPF nao encontrado:\n");

    buscarCPFNaoCadastrado(raiz, cpfNaoCadastrado);
    liberarArvBB(&raiz);


    for ( i = 0; i < 100; i++)
    {
        cpfsAleatorio[i] = cpfs[i];
    }

    embaralharCPFs(cpfsAleatorio);
    printf("\n   Experimento 4 - CPFs em ordem totalmente aleatoria             \n");

    inserirCPFs(&raiz, cpfsAleatorio);
    realizarBuscas(raiz, cpfsBusca);
    printf("\nBusca por CPF nao encontrado:\n");

    buscarCPFNaoCadastrado(raiz, cpfNaoCadastrado);
    liberarArvBB(&raiz);

    printf("\n--- FIM DO EXPERIMENTO ---\n");

}