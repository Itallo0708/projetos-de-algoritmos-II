#include "arvore.h"
#include <iostream>
#include <stack>

using namespace std;

// comparar valores
int maior(int a, int b){
    return(a>b) ? a : b;
}

No* criaNo(int valor){
    No *novo = new No;
    if (novo){
        novo ->valor = valor;
        novo -> esquerda = NULL;
        novo -> direita = NULL;
        novo ->altura = 1;
    }
    return novo;
}

int getAltura(No *no){
    if(no == NULL){
        return 0;
    }
    return no ->altura;
}

int getFatorBalanceamento(No *no){
    if(no = NULL){
        return 0;
    }
    return getAltura(no->esquerda) - getAltura(no->direita);
}

