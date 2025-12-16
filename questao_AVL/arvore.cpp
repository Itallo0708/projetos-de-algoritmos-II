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

No * rotacaoDireita(No * y){
    No *x = y -> esquerda;
    No *T2 = x -> direita;

    x -> direita = y;
    y -> esquerda = T2;

    y -> altura = maior(getAltura(y -> esquerda), getAltura(y -> direita)) + 1;
    x -> altura = maior(getAltura(x -> esquerda), getAltura(x -> direita)) + 1;

    return x;
}

No* rotacaoEsquerda(No *x) {
    No *y = x -> direita;
    No * T2 = y -> esquerda;

    y -> esquerda = x;
    x -> direita = T2;

    x -> altura = maior(getAltura(x -> esquerda), getAltura(x -> direita)) + 1;
    y -> altura = maior(getAltura(y -> esquerda), getAltura(y -> direita)) + 1;

    return y;
}

