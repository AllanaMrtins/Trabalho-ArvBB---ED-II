#include "arvore_binaria_busca.h"

void inserirArvBB(struct ArvBB **R, struct ArvBB *no)
{
    if (*R == NULL)
        *R = no;
    else if (strcmp(no->Chave, (*R)->Chave) < 0) {
        inserirArvBB(&(*R)->Esq, no);
    }
    else {
        inserirArvBB(&(*R)->Dir, no);
    }
}