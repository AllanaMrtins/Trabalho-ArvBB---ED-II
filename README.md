<h1 align="center">Árvore Binária de Busca</h1>

<p>
    Projeto desenvolvido para a disciplina de <strong>Estruturas de Dados II</strong>,
    com o objetivo de implementar e testar uma <strong>Árvore Binária de Busca (ABB)</strong>
    utilizando a linguagem C.
</p>

<h2>Sobre o projeto</h2>

<p>
    O sistema implementa uma Árvore Binária de Busca para o armazenamento e
    gerenciamento de informações de:
</p>

<ul>
    <li>Clientes</li>
    <li>Cidades</li>
</ul>

<p>
    As operações da árvore são realizadas utilizando uma <strong>chave numérica</strong>,
    sendo:
</p>

<ul>
    <li><strong>CPF</strong> para clientes;</li>
    <li><strong>CEP</strong> para cidades.</li>
</ul>

<p>
    O projeto também possui um experimento com <strong>100 CPFs</strong>, utilizado
    para analisar o comportamento das buscas na árvore de acordo com diferentes
    ordens de inserção.
</p>

<h2>Funcionalidades</h2>

<h3>Clientes</h3>

<ul>
    <li>Cadastrar cliente;</li>
    <li>Buscar cliente pelo CPF;</li>
    <li>Remover cliente pelo CPF;</li>
    <li>Exibir clientes em ordem.</li>
</ul>

<h3>Cidades</h3>

<ul>
    <li>Cadastrar cidade;</li>
    <li>Buscar cidade pelo CEP;</li>
    <li>Remover cidade pelo CEP;</li>
    <li>Exibir cidades em ordem.</li>
</ul>

<h3>Outras funcionalidades</h3>

<ul>
    <li>Leitura e validação de CPF e CEP;</li>
    <li>Contagem da quantidade de passos realizados durante uma busca;</li>
    <li>Liberação da memória utilizada pelas árvores;</li>
    <li>Experimento com 100 CPFs e diferentes ordens de inserção.</li>
</ul>

<h2>Estrutura do projeto</h2>

<pre>
Trabalho-ArvBB---ED-II/
│
├── arvore_binaria_busca.h
├── funcoes.c
├── main.c
├── README.md
│
└── output/
    └── main.exe
</pre>

<h3>main.c</h3>

<p>
    Contém a função principal do programa, o menu e as funções responsáveis
    pela interação com o usuário.
</p>

<h3>funcoes.c</h3>

<p>
    Contém as funções de implementação da Árvore Binária de Busca e as demais
    funções utilizadas pelo sistema.
</p>

<h3>arvore_binaria_busca.h</h3>

<p>
    Contém as estruturas de dados, definições e protótipos das funções
    utilizadas no projeto.
</p>

<h2>Estruturas utilizadas</h2>

<p>
    O projeto utiliza estruturas para representar:
</p>

<ul>
    <li>Clientes;</li>
    <li>Endereços;</li>
    <li>Cidades;</li>
    <li>Informações armazenadas nos nós;</li>
    <li>Nós da Árvore Binária de Busca.</li>
</ul>

<p>A árvore possui dois ponteiros em cada nó:</p>

<pre>
        Nó
       / \
     esq dir
</pre>

<p>
    O valor da chave é utilizado para determinar a posição do elemento:
</p>

<ul>
    <li>chave menor → subárvore esquerda;</li>
    <li>chave maior → subárvore direita.</li>
</ul>

<h2>Como executar</h2>

<h3>Compilação</h3>

<p>No terminal, dentro da pasta do projeto:</p>

<pre>
gcc -Wall -Wextra -g3 main.c funcoes.c -o output/main.exe
</pre>

<h3>Execução</h3>

<pre>
./output/main.exe
</pre>

<p>No PowerShell do Windows:</p>

<pre>
.\output\main.exe
</pre>

<h2>Menu</h2>

<p>O sistema disponibiliza as seguintes opções:</p>

<pre>
1  - Testar leitura genérica (CPF ou CEP)
2  - Cadastrar cliente
3  - Buscar cliente (CPF)
4  - Remover cliente (CPF)
5  - Exibir clientes
6  - Cadastrar cidade
7  - Buscar cidade (CEP)
8  - Remover cidade (CEP)
9  - Exibir cidades
10 - Rodar experimento com 100 CPFs
11 - Liberar as árvores da memória
0  - Sair
</pre>

<h2>Tecnologias utilizadas</h2>

<ul>
    <li><strong>Linguagem:</strong> C</li>
    <li><strong>Compilador:</strong> GCC</li>
    <li><strong>IDE:</strong> Visual Studio Code</li>
    <li><strong>Estrutura de dados:</strong> Árvore Binária de Busca (ABB)</li>
    <li><strong>Controle de versão:</strong> Git e GitHub</li>
</ul>

<h2>Objetivos</h2>

<p>O projeto tem como principais objetivos:</p>

<ul>
    <li>Praticar a implementação de uma Árvore Binária de Busca;</li>
    <li>Compreender as operações de inserção, busca e remoção;</li>
    <li>Trabalhar com estruturas, ponteiros e alocação dinâmica em C;</li>
    <li>Analisar a quantidade de passos necessários para realizar buscas;</li>
    <li>Compreender a influência da ordem de inserção no comportamento da árvore.</li>
</ul>

<h2>Autores</h2>
<p>Allana e Janile</p>
<p>
    Projeto desenvolvido como atividade acadêmica da disciplina de
    <strong>Estruturas de Dados II</strong>.
</p>

<p><strong>Allana Martins</strong></p>
