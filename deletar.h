#ifndef DELETAR_H
#define DELETAR_H

// Campo = texto criptografado + espacos. Nao da pra tirar os espacos do final
// porque a criptografia pode gerar espaco (ex.: 'w').
int campo_confere(const char *campo, const char *cript, size_t tam)
{
    if (memcmp(campo, cript, tam) != 0)
        return 0;

    for (size_t i = tam; i < TAM - 1; i++)
    {
        if (campo[i] != ' ')
            return 0;
    }
    return 1;
}

void deletar_senha(const char *arquivo)
{

    // "rb"/"wb": a letra 'q' criptografada vira o caractere 26, que o Windows
    // le como fim de arquivo em modo texto.
    FILE *file = fopen(arquivo, "rb");

    if (file == NULL)
    {
        printf("Nenhuma senha cadastrada ainda.\n");
        return;
    }

    char origem[100], username[100];
    char linha[512];
    int achou = 0;

    printf("Digite a origem da senha que deseja deletar: ");
    if (scanf(" %99[^\n]", origem) != 1)
    {
        fclose(file);
        return;
    }

    printf("Digite o username dessa senha: ");
    if (scanf(" %99[^\n]", username) != 1)
    {
        fclose(file);
        return;
    }

    FILE *temp = fopen("temp.csv", "wb");

    if (temp == NULL)
    {
        printf("Erro ao abrir o arquivo.\n");
        fclose(file);
        return;
    }

    char *origem_cript = criptografar(origem);
    char *username_cript = criptografar(username);
    size_t tam_origem = strlen(origem);
    size_t tam_username = strlen(username);

    while (fgets(linha, sizeof(linha), file) != NULL)
    {

        // so confere linhas de senha (o cabecalho e curto demais)
        if (achou == 0 && strlen(linha) >= 4 * TAM - 1 &&
            linha[TAM - 1] == ',' && linha[2 * TAM - 1] == ',' && linha[3 * TAM - 1] == ',')
        {

            if (campo_confere(linha, origem_cript, tam_origem) &&
                campo_confere(linha + TAM, username_cript, tam_username))
            {
                achou = 1;
                continue; // nao copia a linha deletada
            }
        }
        fputs(linha, temp);
    }

    // arquivo novo sem a linha deletada substitui o original
    free(origem_cript);
    free(username_cript);
    fclose(file);
    fclose(temp);

    if (achou == 0)
    {
        remove("temp.csv");
        printf("Origem ou username nao encontrado.\n");
        return;
    }

    if (remove(arquivo) != 0)
    {
        remove("temp.csv");
        printf("Erro ao atualizar o arquivo.\n");
        return;
    }

    if (rename("temp.csv", arquivo) != 0)
    {
        printf("Erro ao atualizar o arquivo. As senhas ficaram salvas em temp.csv\n");
        return;
    }

    printf("\nSenha deletada com sucesso!\n");
}

#endif