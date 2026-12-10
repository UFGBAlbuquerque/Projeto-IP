#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define L 4
#define TAM 101
const char *lista[] = {"origem", "username", "email", "senha"};

#define P 52

void limpar_tela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausar() {
    printf("\nPressione ENTER para continuar...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}

int ArqExist(char *arquivo){
    printf("...verificando existência de arquivos essenciais...\n");
    if (access(arquivo, F_OK) == 0) return 0;
    else {
        printf("ARQUIVO ESSENCIAL NÃO ENCONTRADO!\n");
        return 1;
    }
}

int CriaArq(char *arquivo){
    printf("...criando arquivos essenciais...\n");
    FILE *file = fopen(arquivo, "w");
    if (file == NULL) {
        printf("ERRO CRITICO!\n");
        return 1;
    }
    fclose(file);
    return 0;
}

int ArqValid(char *arquivo){
    printf("...validando integridade de arquivos essenciais...\n");
    FILE *file = fopen(arquivo, "r");
    char pass[P];
    int CSV = 1000;
    char csv[CSV];

    if (file == NULL) {
        printf("ERRO CRITICO!\n");
        return 1;
    }
    if (strcmp(arquivo, "pass.txt") == 0){
        if(fgets(pass, P, file) == NULL){
            fclose(file);
            return 1;
        }
        else {
            fclose(file);
            return 0;
        }
    }
    else if (strcmp(arquivo, "pass.csv") == 0){
        if(fgets(csv, CSV, file) == NULL){
            fclose(file);
            return 1;
        }
        char *coluna = strtok(csv, ",\r\n");
        for (int i = 0; i < L; i++){
            if (coluna == NULL || strcmp(coluna, lista[i]) != 0) {
                fclose(file);
                return 1;
            }
            coluna = strtok(NULL, ",\r\n");
        }
        fclose(file);
        return 0;
    }
    else {
        printf("ERRO CRITICO!\n");
        fclose(file);
        exit(1);
    }
}

char *criptografar(char* frase){
    int i = 0;
    char letra = 'a';
    size_t len = strlen(frase);
    char *Ffrase = malloc(len+1);
    while (letra != '\0' && i < len){
        letra = frase[i];
        if (letra != '\n' && letra != '\0'){
            for (int y = 0; y < 20; y++){
                letra++;
                if (letra > 126) letra = 20;
            }
        }
        Ffrase[i] = letra;
        i++;
    }
    Ffrase[len] = '\0';
    return Ffrase;
}

char *descriptografar(char* frase){
    int i = 0;
    char letra = 'a';
    size_t len = strlen(frase);
    char *Ffrase = malloc(len+1);
    while (letra != '\0' && i < len){
        letra = frase[i];
        if (letra != '\n' && letra != '\0'){
            for (int y = 0; y < 20; y++){
                letra--;
                if (letra < 20) letra = 126;
            }
        }
        Ffrase[i] = letra;
        i++;
    }
    Ffrase[len] = '\0';
    return Ffrase;
}

void ValidarArq(char *arquivo){
    int CSV = 100;
    char csv[CSV];
    FILE *file = fopen(arquivo, "r+");
    if (file == NULL) {
        printf("ERRO CRITICO!\n");
        exit(1);
    }
    if (strcmp(arquivo, "pass.txt") == 0){
        char *pass = malloc(sizeof(char)*P);
        if (pass == NULL){
            printf("ERRO CRÍTICO!\n");
            exit(1);
        }
        printf("INSIRA UMA SENHA MESTRA (max. 50 car.): ");
        if (fgets(pass, P, stdin) != NULL) {
            pass[strcspn(pass, "\n")] = '\0';
        }
        char *pass_cript = criptografar(pass);
        fprintf(file, "%s", pass_cript);
        free(pass_cript);
        free(pass);
    }
    else if (strcmp(arquivo, "pass.csv") == 0){
        if(fgets(csv, CSV, file) == NULL) fprintf(file, "origem,username,email,senha\n");
        else{
            char *coluna = strtok(csv, ",\r\n");
            for (int i = 0; i < L; i++){
                if (coluna == NULL || strcmp(coluna, lista[i]) != 0){
                    printf("ERRO CRÍTICO, CORRUPCAO DE ARQUIVO\n");
                    fclose(file);
                    exit(1);   
                }
                coluna = strtok(NULL, ",\r\n");
            }
        }
    }
    fclose(file);
}

void adicionar_senha(char *arquivo){
    char origem[100];
    char username[100];
    char email[100];
    char senha[100];

    FILE *file = fopen(arquivo, "a");

    if (file == NULL) {
        printf("ERRO CRITICO!\n");
        exit(1);
    }

    printf("Digite as seguintes informacoes da nova senha:\n\n");

    printf("Origem: ");
    scanf(" %99[^\n]", origem);
    char *origem_cript = criptografar(origem);
    fprintf(file, "%-100s,", origem_cript);

    printf("Username: ");
    scanf(" %99[^\n]", username);
    char *username_cript = criptografar(username);
    fprintf(file, "%-100s,", username_cript);

    printf("Email: ");
    scanf(" %99[^\n]", email);
    char *email_cript = criptografar(email);
    fprintf(file, "%-100s,", email_cript);

    printf("Senha: ");
    scanf(" %99[^\n]", senha);
    char *senha_cripto = criptografar(senha);
    fprintf(file, "%-100s\n", senha_cripto);

    free(origem_cript);
    free(username_cript);
    free(email_cript);
    free(senha_cripto);
    fclose(file);

    printf("\nSenha adicionada com sucesso!\n");
}

void remover_espacos_direita(char *str) {
    int i = strlen(str) - 1;
    while (i >= 0 && str[i] == ' ') {
        str[i] = '\0';
        i--;
    }
}

void listar_senha(const char* file_name) {
    FILE *arq;
    char linha[512];
    char cript[4][TAM];
    char *origem, *username, *email, *senha;
    int encontrou = 0;
    int i;

    arq = fopen(file_name, "r");
    if (arq == NULL) {
        printf("Nenhuma senha cadastrada ainda.\n");
        return;
    }

    /* Cada campo é gravado com largura fixa (100 caracteres + vírgula),
       então os campos são lidos pela posição e não pelas vírgulas.
       Assim, vírgulas digitadas dentro de um campo não quebram a leitura,
       e o cabeçalho "origem,username,email,senha" é ignorado (é curto demais). */
    while (fgets(linha, sizeof(linha), arq) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0';

        if (strlen(linha) < 4 * TAM - 1) continue;
        if (linha[TAM - 1] != ',' || linha[2 * TAM - 1] != ',' || linha[3 * TAM - 1] != ',') continue;

        for (i = 0; i < 4; i++) {
            memcpy(cript[i], linha + i * TAM, TAM - 1);
            cript[i][TAM - 1] = '\0';
            remover_espacos_direita(cript[i]);
        }

        origem   = descriptografar(cript[0]);
        username = descriptografar(cript[1]);
        email    = descriptografar(cript[2]);
        senha    = descriptografar(cript[3]);

        printf("-----------------------------\n");
        printf("Origem: %s\nUsername: %s\nEmail: %s\nSenha: %s\n",
               origem, username, email, senha);

        free(origem);
        free(username);
        free(email);
        free(senha);
        encontrou = 1;
    }

    if (!encontrou) {
        printf("Nenhuma senha cadastrada ainda.\n");
    }

    fclose(arq);
}

void change_pwd(const char *arquivo){
    FILE *file = fopen(arquivo, "r+");

    if (file == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    char origem[100], origem_lida[101];
    char nova_senha[100], buffer[512];
    int achou = 0;
    long pos = 0;

    printf("Digite a origem da senha que deseja alterar: ");
    scanf(" %99[^\n]", origem);

    char *origem_cript = criptografar(origem);

    while (1) {
        pos = ftell(file);
        if (fgets(buffer, sizeof(buffer), file) == NULL) break;

        if (sscanf(buffer, "%100[^,]", origem_lida) == 1) {
            remover_espacos_direita(origem_lida);

            if (strcmp(origem_lida, origem_cript) == 0) {
                achou = 1;
                break;
            }
        }
    }

    free(origem_cript);

    if (achou == 0) {
        printf("Origem nao encontrada.\n");
        fclose(file);
        return;
    }

    printf("Digite a nova senha: ");
    scanf(" %99[^\n]", nova_senha);

    do {
        printf("Digite a nova senha novamente: ");
        scanf(" %511[^\n]", buffer);

        if (strcmp(nova_senha, buffer) != 0) {
            printf("As senhas nao sao identicas.\n");
        }
    } while (strcmp(nova_senha, buffer) != 0);

    fseek(file, pos + TAM*3, SEEK_SET);

    char *senha_cripto = criptografar(nova_senha);
    fprintf(file, "%-100s", senha_cripto);

    free(senha_cripto);
    fclose(file);
    printf("\nSenha alterada com sucesso!\n");
}
