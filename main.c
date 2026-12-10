#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"
#include "deletar.h"

// void inicializa();

int main(){
   // inicializa();
    int operacao;
    while(1){
        limpar_tela();
        printf("Insira o numero da Operação desejada!\n");
        printf("1 - Listar senhas\n");
        printf("2 - Deletar senha\n");
        printf("3 - Adicionar senha\n");
        printf("4 - Alterar Senha\n");
        printf("0 - Encerrar programa\n> ");
        scanf("%d", &operacao);

        limpar_tela();
        switch (operacao){
        case 1:
            listar_senha("pass.csv");
            pausar();
            break;
        case 2:
            deletar_senha("pass.csv");
            pausar();
            break;
        case 3:
            adicionar_senha("pass.csv");
            pausar();
            break;
        case 4:
            change_pwd("pass.csv");
            pausar();
            break;
        case 0:
            return 0;
        default:
            printf("Opcao invalida!\n");
            pausar();
            break;
        }
    }
}

// void inicializa(){
//     limpar_tela();
//     if (ArqExist("pass.txt") == 1) {
//         if(CriaArq("pass.txt") == 1) exit(1);
//     }
//     if (ArqValid("pass.txt") == 1) ValidarArq("pass.txt");
//     if (ArqExist("pass.csv") == 1) {
//         if(CriaArq("pass.csv") == 1) exit(1);
//     }
//     if (ArqValid("pass.csv") == 1) ValidarArq("pass.csv");

//     limpar_tela();
//     printf("Insira sua senha mestra para entrar: ");
//     char *pass = malloc(sizeof(char)*P);
//     char *pass2 = malloc(sizeof(char)*P);
//     if (fgets(pass, P, stdin) != NULL) {
//         pass[strcspn(pass, "\n")] = '\0';
//     }

//     FILE *file = fopen("pass.txt", "r+");
//     fgets(pass2, P, file);
//     char *pass_desc = descriptografar(pass2);

//     if (strcmp(pass, pass_desc) != 0){
//         printf("SENHA INCORRETA!\n");
//         free(pass);
//         free(pass2);
//         free(pass_desc);
//         fclose(file);
//         exit(1);
//     }

//     free(pass);
//     free(pass2);
//     free(pass_desc);
//     fclose(file);
// }