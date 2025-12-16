#ifndef ARVORE_H
#define ARVORE_H

#include<iostream>

struct No {
    No *esquerda;
    int valor;
    No *direita;
    int altura;
};

No* criaNo(int valor);
bool inserir(No **raiz, int valor);
bool remover(No **raiz, int valor);
No* pesquisar(No **raiz, int valor);
void mostrarArvore(No **raiz);
int getAltura(No *no);

#endif