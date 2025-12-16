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
    if(no == NULL){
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

No* insercao(No* no, int valor, bool &sucesso){
    if (no == NULL){
        sucesso = true;
        return criaNo(valor);
    }

    if (valor < no -> valor){
        no -> esquerda = insercao(no -> esquerda, valor, sucesso);
    }
    else if (valor > no -> valor){
        no -> direita = insercao(no -> direita, valor, sucesso); 
    }
    else{
        sucesso = false;
        return no;
    }

    no -> altura = 1 + maior(getAltura(no -> esquerda), getAltura(no -> direita));

    // balancear

    int balanceamento = getFatorBalanceamento(no);

    if (balanceamento > 1 && valor < no -> esquerda -> valor){
        return rotacaoDireita(no);
    }

    if (balanceamento < -1 && valor > no-> direita->valor){
        return rotacaoEsquerda(no);
    }

    if (balanceamento > 1 && valor > no -> esquerda -> valor){
        no -> esquerda = rotacaoEsquerda(no -> esquerda);
        return rotacaoDireita(no);
    }
    if (balanceamento < -1 && valor < no ->direita -> valor){
        no -> direita = rotacaoDireita(no -> direita);
        return rotacaoEsquerda(no);
    }

    return no;
}

bool inserir (No **raiz, int valor){
    bool sucesso = false;
    *raiz = insercao(*raiz, valor, sucesso);
    return sucesso;
}

// remoção
No *menorvalor(No *no){
    No *atual = no;
    while (atual -> esquerda != NULL)
    {
        atual = atual ->esquerda;
    }
    return atual;
}

No* remocao(No* raiz, int valor, bool &sucesso){
    if (raiz == NULL){
        sucesso = false;
        return raiz;
    }

    if (valor < raiz -> valor){
        raiz -> esquerda = remocao(raiz -> esquerda, valor , sucesso);
    }
    else if (valor > raiz -> valor){
        raiz -> direita = remocao(raiz -> direita, valor, sucesso);
    }
    else{
        sucesso = true;
    

        // 1 ou 0 filhos
        if ((raiz -> esquerda == NULL) || (raiz -> direita == NULL)){
            No *temp = raiz -> esquerda ? raiz -> esquerda : raiz -> direita;
    
            if (temp == NULL){
            temp = raiz;
            raiz = NULL;
        }
         else {
            *raiz = *temp;
        }
        delete temp;
    }
        else {
        No *temp = menorvalor(raiz -> direita);
        raiz -> valor = temp -> valor;
        raiz -> direita = remocao(raiz -> direita, temp -> valor, sucesso);
        }
    }
    if (raiz == NULL){
        return raiz;
    }
    raiz -> altura = 1 + maior(getAltura(raiz->esquerda), getAltura(raiz->direita));

    int balanceamento = getFatorBalanceamento(raiz);

    // verificando balanceamento
    if (balanceamento > 1 && getFatorBalanceamento(raiz -> esquerda) >= 0){
        return rotacaoDireita(raiz);
    }
    if (balanceamento > 1 && getFatorBalanceamento(raiz ->esquerda) < 0){
        raiz -> esquerda = rotacaoEsquerda(raiz -> esquerda);
        return rotacaoDireita(raiz);
    }
    if (balanceamento < -1 && getFatorBalanceamento(raiz -> direita) <= 0){
        return rotacaoEsquerda(raiz);
    }
    if (balanceamento < -1 && getFatorBalanceamento(raiz -> direita) > 0){
        raiz -> direita = rotacaoDireita(raiz -> direita);
        return rotacaoEsquerda(raiz);
    }
    return raiz;
}

bool remover(No **raiz, int valor){
    bool sucesso = false;
    *raiz = remocao(*raiz, valor, sucesso);
    return sucesso;
}

No* pesquisar(No **raiz, int valor){
    if (raiz == NULL || *raiz == NULL){
        return NULL;
    }
    No* atual = *raiz;
    if (atual -> valor == valor){
        return atual;
    }
    if (valor < atual -> valor){
        return pesquisar(&(atual -> esquerda), valor);
    }
    return pesquisar (&(atual -> direita), valor);
}

void mostrarArvore(No **raiz){
    if (raiz == NULL || *raiz == NULL){
        cout << "Arvore vazia" << endl;
        return;
    }

    stack<No*> pilhaGlobal;
    pilhaGlobal.push(*raiz);

    int nVazios = 32;
    bool linhaVazia = false;

    cout << endl;
    cout << "---------------------------------------------------"<< endl;

    while (linhaVazia == false)
    {
        stack<No*> pilhaLocal;
        linhaVazia = true;

        for(int j = 0; j < nVazios; j++){
            cout <<' ';
        }
        while(pilhaGlobal.empty() == false){
            No* temp = pilhaGlobal.top();
            pilhaGlobal.pop();

            if (temp != NULL){
                cout << temp -> valor;
                pilhaLocal.push(temp -> esquerda);
                pilhaLocal.push(temp -> direita);

                if (temp -> esquerda != NULL || temp -> direita != NULL){
                    linhaVazia = false;
                }
            }
            else {
                 cout << "--";
                pilhaLocal.push(NULL);
                pilhaLocal.push(NULL);
                }
            for ( int j = 0; j < nVazios * 2 -2; j++){
                cout << ' ';
            }
            }
            cout << endl;

            nVazios = nVazios / 2;

            while (pilhaLocal.empty() == false)
            {
                pilhaGlobal.push(pilhaLocal.top());
                pilhaLocal.pop();
            }
            
        }
    cout << "---------------------------------------------------" << endl;
    }