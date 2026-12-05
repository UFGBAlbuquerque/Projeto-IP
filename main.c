#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

void inicializa();

int main(){
    inicializa();
    int operacao;
    while(1){
        printf("Insira o numero da Operação desejada!\n1 - Listar senhas\n2 - Deletar senha\n3 - Adicionar senha\n4 - Alterar Senha\n0 - Encerrar programa\n");
        scanf("%d", &operacao);
        switch (operacao){
        case 1:
            //Chama função de listar todas as senhas
            break;
        case 2:
            //Chama função de deletar uma dada senha
            break;
        case 3:
            //Chama função de adicionar uma senha
            break;
        case 4:
            //Chama função de alterar uma senha
            break;
        case 0:
            //Encerra o programa
            return 0;
        }
    }
}

void inicializa(){
    if (ArqExist("pass.txt") == 1) {
        if(CriaArq("pass.txt") == 1) exit(1);
    }
    if (ArqValid("pass.txt") == 1) ValidarArq("pass.txt");
    if (ArqExist("pass.csv") == 1) {
        if(CriaArq("pass.csv") == 1) exit(1);
    }
    if (ArqValid("pass.csv") == 1) ValidarArq("pass.csv");
    //adicionar lógica para fazer o usuário inserir a senha mestra dele e prosseguir com o programa aqui
}