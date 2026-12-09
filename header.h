#include <stdio.h>
#include <unistd.h>
#include <string.h>

// define a qtd de colunas no arquivo csv e os nomes de tais colunas em ordem
#define L 4
const char *lista[] = {"origem", "username", "email", "senha"};

//define o tamanho máximo da senha mestra
#define P 52

// verifica se um dado arquivo existe, se sim retorna 0, se não retorna 1
int ArqExist(char *arquivo){
    printf("...verificando existência de arquivos essênciais...\n");
    if (access(arquivo, F_OK) == 0) return 0;
    else {
        printf("ARQUIVO ESSÊNCIAL NÃO ENCONTRADO!\n");
        return 1;
    }
}

// Cria um arquivo de determinado nome
int CriaArq(char *arquivo){
    printf("...criando arquivos essênciais...\n");
    FILE *file = fopen(arquivo, "w");
    if (file == NULL) {
        printf("ERRO CRITICO!\n");
        return 1;
    }
    fclose(file);
    return 0;
}

// valida o status do arquivo da senha mestra e do csv
int ArqValid(char *arquivo){
    printf("...validando integridade de arquivos essênciais...\n");
    FILE *file = fopen(arquivo, "r");
    //Strings onde armazenar as informações lidas dos arquivos a serem validados
    //Valor da string de pass representa a quantia de caracteres que um input pode ter.
    //Valor de CSV foi provisóriamente setado para 1000, mas idealmente teria a qtd exata de caracteres encontrados na primeira linha do csv
    char pass[P];
    int CSV = 1000;
    char csv[CSV];

    if (file == NULL) {
        printf("ERRO CRITICO!\n");
        return 1;
    }
    //Se o arquivo a ser validado for o da senha mestra, somente checa se há alguma coisa nele.
    if (strcmp(arquivo, "pass.txt") == 0){
        if(fgets(pass, P-2, file) == NULL){
            fclose(file);
            return 1;
        }
        else {
            fclose(file);
            return 0;
        }
    }
    //Se o arquivo a ser validado for o csv, checa se os campos da primeira linha foram inseridos corretamente
    else if (strcmp(arquivo, "pass.csv") == 0){
        if(fgets(csv, CSV, file) == NULL){
            fclose(file);
            return 1;
        }
        char *coluna = strtok(csv, ",");
        for (int i = 0; i < L; i++){
            if (strcmp(coluna, lista[i]) != 0) return 1;
            coluna = strtok(NULL, ",");
        }
        fclose(file);
        return 0;
    }
    //Se o arquivo que foi aberto não corresponde aos dois arquivos que o programa trabalha...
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
                if (letra >= 91 && letra < 96) letra = 41;
                if (letra >= 123) letra = 97;
            }
        }
        Ffrase[i] = letra;
        i++;
    }
    Ffrase[i] = '\0';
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
                if (letra <= 40) letra = 90;
                if (letra <= 96 && letra > 90) letra = 122;
            }
        }
        Ffrase[i] = letra;
        i++;
    }
    Ffrase[i] = '\0';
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
            free(pass);
            exit(1);
        }
        printf("INSIRA UMA SENHA MESTRA (max. 50 car.)\n");
        if (fgets(pass, P, stdin) != NULL) {
            pass[strcspn(pass, "\n")] = '\0';
        }
        pass = criptografar(pass);
        fprintf(file, "%s", pass);
        free(pass);
    }
    else if (strcmp(arquivo, "pass.csv") == 0){
        if(fgets(csv, CSV, file) == NULL) fprintf(file, "origem,username,email,senha");
        else{
            char *coluna = strtok(csv, ",");
            for (int i = 0; i < L; i++){
                if (strcmp(coluna, lista[i]) != 0){
                    printf("ERRO CRÍTICO, CORRUPCAO DE ARQUIVO\n");
                    fclose(file);
                    exit(1);   
                }
                coluna = strtok(NULL, ",");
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

    printf("digite as seguintes informacoes da nova senha:\n");

    printf("origem:");
    scanf(" %[^\n]", origem);
    char *origem_cript = criptografar(origem);
    fprintf(file, "%-100s," ,origem_cript);


    printf("\nusername:");
    scanf(" %[^\n]", username);
    char *username_cript = criptografar(username);
    fprintf(file, "%-100s," ,username_cript);

    printf("\nemail:");
    scanf(" %[^\n]", email);
    char *email_cript = criptografar(email);
    fprintf(file, "%-100s," ,email_cript);

    printf("\nsenha:");
    scanf(" %[^\n]", senha);
    char *senha_cripto=criptografar(senha);
    fprintf(file, "%-100s\n" ,senha_cripto);

    free(origem_cript);
    free(username_cript);
    free(email_cript);
    free(senha_cripto);
    
    
}
// funcao auxiliar para remover espacos em branco no final da string
void remover_espacos_direita(char *str) {
    int i = strlen(str) - 1;
    while (i >= 0 && (str[i] == ' ' || str[i] == '\r' || str[i] == '\n')) {
        str[i] = '\0';
        i--;
    }
}

void listar_senha(const char* file_name) {
    FILE *arq = fopen(file_name, "rt");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo pass.csv!\n");
        exit(1);
    }
    char origem_cript[101];
    char username_cript[101];
    char email_cript[101];
    char senha_cript[101];

    while (fscanf(arq, " %100[^,],%100[^,],%100[^,],%100[^\n]",
                  origem_cript, username_cript, email_cript, senha_cript) == 4) {
        
        // Remove o preenchimento de espaços
        remover_espacos_direita(origem_cript);
        remover_espacos_direita(username_cript);
        remover_espacos_direita(email_cript);
        remover_espacos_direita(senha_cript);

        char *origem = descriptografar(origem_cript);
        char *username = descriptografar(username_cript);
        char *email = descriptografar(email_cript);
        char *senha = descriptografar(senha_cript);

        printf("-----------------------------\n");
        printf("Origem: %s\nUsername: %s\nEmail: %s\nSenha: %s\n",
               origem, username, email, senha);

        free(origem);
        free(username);
        free(email);
        free(senha);
    }
    fclose(arq);
}
