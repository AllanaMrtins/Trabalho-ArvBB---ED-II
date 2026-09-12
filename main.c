#include "arvore_binaria_busca.h"

void exibirMenu(void);
void limparBuffer(void);
void testarLeituraGenerica(void);
void cadastrarClienteManual(ArvBB **raizClientes);
void buscarClienteMenu(ArvBB *raizClientes);
void removerClienteMenu(ArvBB **raizClientes);
void cadastrarCidadeManual(ArvBB **raizCidades);
void buscarCidadeMenu(ArvBB *raizCidades);
void removerCidadeMenu(ArvBB **raizCidades);

int main(void){

    ArvBB *raizClientes = NULL;
    ArvBB *raizCidades = NULL;
    int opcao;

    // Pega a hora do computador para o embaralhamento sair diferente
    // toda vez que o programa rodar.
    srand(time(NULL));

    do
    {
        exibirMenu();

        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao)
        {
        case 1:
            testarLeituraGenerica();
            break;

        case 2:
            cadastrarClienteManual(&raizClientes);
            break;

        case 3:
            printf("\nDigite o CPF (11 digitos) a buscar: ");
            buscarClienteMenu(raizClientes);
            break;

        case 4:
            removerClienteMenu(&raizClientes);
            break;

        case 5:
            printf("\n    Lista de clientes    \n");
            exibirArvBB(raizClientes, 1);
            break;

        case 6:
            cadastrarCidadeManual(&raizCidades);
            break;

        case 7:
            printf("\nDigite o CEP (8 digitos) a buscar: ");
            buscarCidadeMenu(raizCidades);
            break;

        case 8:
            removerCidadeMenu(&raizCidades);
            break;

        case 9:
            printf("\n    Lista de cidades    \n");
            exibirArvBB(raizCidades, 2);
            break;

        case 10:
            rodarexperimentoCPFs();
            break;

        case 11:
            liberarArvBB(&raizClientes);
            liberarArvBB(&raizCidades);
            printf("\nAs duas arvores foram liberadas da memoria.\n");
            break;

        case 0:
            printf("\nEncerrando o programa...\n");
            break;

        default:
            printf("\nOpcao invalida!\n");
            break;
        }

    } while (opcao != 0);

    liberarArvBB(&raizClientes);
    liberarArvBB(&raizCidades);

    return 0;
}


void exibirMenu(void){

    printf(
        "\n"
        "           ARVORE BINARIA DE BUSCA - MENU            \n"
        "---------------------------------------------------  \n"
        "| (c) Funcao generica de leitura                     |\n"
        "|   1  - Testar leitura generica (CPF ou CEP)        |\n"
        " ---------------------------------------------------  \n"
        "| (d)/(e) Arvore de CLIENTES                         |\n"
        "|   2  - Cadastrar cliente                           |\n"
        "|   3  - Buscar cliente (CPF)                        |\n"
        "|   4  - Remover cliente (CPF)                       |\n"
        "|   5  - Exibir clientes                             |\n"
        " ---------------------------------------------------  \n"
        "| (d)/(e) Arvore de CIDADES                          |\n"
        "|   6  - Cadastrar cidade                            |\n"
        "|   7  - Buscar cidade (CEP)                         |\n"
        "|   8  - Remover cidade (CEP)                        |\n"
        "|   9  - Exibir cidades                              |\n"
        " ---------------------------------------------------  \n"
        "| (f) Experimento com 100 CPFs                       |\n"
        "|   10 - Rodar experimento (4 ordens x busca)        |\n"
        " ---------------------------------------------------  \n"
        "| Utilitario                                         |\n"
        "|   11 - Liberar as arvores (memoria)                |\n"
        "|   0  - Sair                                        |\n"
        " ---------------------------------------------------  \n"
        "Escolha uma opcao: "
    );
}


void limparBuffer(void){

    int a;

    while ((a = getchar()) != '\n' && a != EOF);
}


void testarLeituraGenerica(void){

    char valor[100];
    int opcao;

    printf("\nO que deseja informar?\n");
    printf("1 - CPF (11 digitos)\n");
    printf("2 - CEP (8 digitos)\n");
    printf("Opcao: ");

    scanf("%d", &opcao);
    limparBuffer();

    if (opcao == 1)
    {
        printf("Digite o CPF: ");
        lerDocumento(valor, 11);
        limparBuffer();
    }
    else if (opcao == 2)
    {
        printf("Digite o CEP: ");
        lerDocumento(valor, 8);
        limparBuffer();
    }
    else
    {
        printf("Opcao invalida!\n");
        return;
    }

    printf("Valor aceito: %s\n", valor);
}


void cadastrarClienteManual(ArvBB **raizClientes){

    Cliente cliente;
    int chave;

    printf("\n    Cadastro de cliente    \n");

    printf("Nome: ");
    fgets(cliente.Nome, sizeof(cliente.Nome), stdin);
    cliente.Nome[strcspn(cliente.Nome, "\n")] = '\0';


    printf("CPF: ");
    lerDocumento(cliente.CPF, 11);
    limparBuffer();

    // Converte o CPF de texto para numero, pois a arvore compara a chave com numero.
    chave = atoi(cliente.CPF);

    printf("Telefone: ");
    fgets(cliente.Fone, sizeof(cliente.Fone), stdin);
    cliente.Fone[strcspn(cliente.Fone, "\n")] = '\0';

    printf("Ano de nascimento: ");
    scanf("%d", &cliente.AnoNascimento);
    limparBuffer();

    printf("Genero: ");
    fgets(cliente.Genero, sizeof(cliente.Genero), stdin);
    cliente.Genero[strcspn(cliente.Genero, "\n")] = '\0';

    printf("CEP: ");
    lerDocumento(cliente.End.CEP, 8);

    if (inserirArvBB(raizClientes, chave, 1, &cliente))
        printf("\nCliente cadastrado com sucesso!\n");
    else
        printf("\nJa existe um cliente com esse CPF.\n");
}


void buscarClienteMenu(ArvBB *raizClientes){

    char cpfTexto[100];
    int chave;
    int passos;
    ArvBB *resultado;

    lerDocumento(cpfTexto, 11);

    chave = atoi(cpfTexto);

    resultado = buscarArvBB(raizClientes, chave);

    if (resultado != NULL)
    {
        printf("\nCliente encontrado:\n");

        exibirCliente(resultado->info.dado.cliente);

        buscarComPassos(raizClientes, chave, &passos);

        printf("Numero de passos ate encontrar: %d\n", passos);
    }
    else
    {
        printf("\nCPF nao encontrado.\n");
    }
}


void removerClienteMenu(ArvBB **raizClientes){

    char cpfTexto[100];
    int chave;

    printf("\nDigite o CPF (11 digitos) que deseja remover: ");

    lerDocumento(cpfTexto, 11);

    chave = atoi(cpfTexto);

    if (removerArvBB(raizClientes, chave))
        printf("\nCliente removido com sucesso!\n");
    else
        printf("\nCPF nao encontrado.\n");
}


void cadastrarCidadeManual(ArvBB **raizCidades){

    Cidades cidade;
    int chave;

    printf("\n    Cadastro de cidade    \n");

    printf("CEP (8 digitos): ");
    lerDocumento(cidade.CEP, 8);
    limparBuffer();

    chave = atoi(cidade.CEP);

    printf("Cidade: ");
    fgets(cidade.Cidade, sizeof(cidade.Cidade), stdin);
    cidade.Cidade[strcspn(cidade.Cidade, "\n")] = '\0';

    printf("Estado: ");
    fgets(cidade.Estado, sizeof(cidade.Estado), stdin);
    cidade.Estado[strcspn(cidade.Estado, "\n")] = '\0';

    printf("Rua: ");
    fgets(cidade.Rua, sizeof(cidade.Rua), stdin);
    cidade.Rua[strcspn(cidade.Rua, "\n")] = '\0';

    printf("Bairro: ");
    fgets(cidade.Bairro, sizeof(cidade.Bairro), stdin);
    cidade.Bairro[strcspn(cidade.Bairro, "\n")] = '\0';

    if (inserirArvBB(raizCidades, chave, 2, &cidade))
        printf("\nCidade cadastrada com sucesso!\n");
    else
        printf("\nJa existe uma cidade com esse CEP.\n");
}


void buscarCidadeMenu(ArvBB *raizCidades){

    char cepTexto[100];
    int chave;
    int passos;
    ArvBB *resultado;

    lerDocumento(cepTexto, 8);

    chave = atoi(cepTexto);

    resultado = buscarArvBB(raizCidades, chave);

    if (resultado != NULL)
    {
        printf("\nCidade encontrada:\n");

        exibirCidade(resultado->info.dado.cidade);

        buscarComPassos(raizCidades, chave, &passos);

        printf("Numero de passos ate encontrar: %d\n", passos);
    }
    else
    {
        printf("\nCEP nao encontrado.\n");
    }
}


void removerCidadeMenu(ArvBB **raizCidades){

    char cepTexto[100];
    int chave;

    printf("\nDigite o CEP (8 digitos) a remover: ");

    lerDocumento(cepTexto, 8);

    chave = atoi(cepTexto);

    if (removerArvBB(raizCidades, chave))
        printf("\nCidade removida com sucesso!\n");
    else
        printf("\nCEP nao encontrado.\n");
}