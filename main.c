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
            adicionar_senha("pass.csv");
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
    printf("Insira sua senha mestra para entrar!\n");
    char *pass = malloc(sizeof(char)*P);
    char *pass2 = malloc(sizeof(char)*P);
    if (fgets(pass, P, stdin) != NULL) {
        pass[strcspn(pass, "\n")] = '\0';
    }
    FILE *file = fopen("pass.txt", "r+");
    fgets(pass2, P-2, file);
    if (strcmp(pass, descriptografar(pass2)) != 0){
        printf("SENHA INCORRETA!\n");
        free(pass);
        free(pass2);
        fclose(file);
        exit(1);
    }
    free(pass);
    free(pass2);
    fclose(file);
}
