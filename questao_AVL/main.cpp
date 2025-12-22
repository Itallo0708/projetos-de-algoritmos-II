// Itallo Fernando Cavalcante do Nascimento
// Pedro da Silva Mendes 
#include <iostream>
#include <cstdlib>
#include "arvore.h"

using namespace std;

int main(void){
    
    No *raiz = NULL;
    int opcao;
    int valor;

    while(1){
        cout << "BEM VINDO A ARVORE AVL \n"; 
        cout << "1- Inserir valor \n";
        cout << "2- Remover valores \n";
        cout << "3- Consultar valor \n";
        cout << "4- Mostrar arvore \n";
        cout << "5- Sair \n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao)
        {
        case 1:
            cout << "Insira o valor: ";
            cin >> valor;
            if (inserir(&raiz, valor)){
                cout << "Valor inserido com sucesso ! \n";
            }
            else{
                cout <<"Erro ao inserir nó \n";
            }
            break;
        
        case 2:
            cout << "Insira o valor a ser removido: ";
            cin >> valor;
            if(remover(&raiz, valor)){
                cout<< "Valor removido com sucesso! \n";
            }
            else{
                cout <<"Erro ao remover ! \n";
            }
            break;
        
        case 3: 
            cout <<"Insira o valor a ser pesquisado: ";
            cin >> valor;
            if (pesquisar(&raiz, valor)){
                cout << "Valor " << valor <<" encontrado na arvore \n";
            }
            else{
                cout <<"Valor nao foi encontrado na arvore\n ";
            }
            break;
        
        case 4:
            cout <<"Mostrando arvore: \n";
            mostrarArvore(&raiz);
            break;
        
        case 5:
            cout <<"Saindo do programa...\n";
            exit(0);
        
        default:
            cout <<"Insira uma opcao valida ! \n";
        }
    }
}
