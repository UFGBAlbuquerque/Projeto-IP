# Gerenciador de Senhas em C (`Projeto-IP`)

Gerenciador de credenciais via linha de comando (CLI) desenvolvido em linguagem C. O sistema permite cadastrar, listar, alterar e remover senhas localmente, armazenando os dados criptografados em um arquivo CSV de largura fixa (`pass.csv`).

---

## Funcionalidades

- **Adicionar senha:** Cadastra uma nova credencial contendo **Origem**, **Username**, **E-mail** e **Senha**, salvando os dados criptografados no arquivo `pass.csv`.
- **Listar senhas:** Lê os registros armazenados, descriptografa cada campo e exibe todas as credenciais formatadas no terminal.
- **Alterar senha:** Localiza um registro pela **Origem**, solicita a nova senha com confirmação (digitação dupla) e sobrescreve diretamente o campo da senha no arquivo.
- **Deletar senha:** Busca um registro específico combinando **Origem** e **Username** e o remove de forma segura por meio de reescrita em arquivo temporário.
- **Suporte a Senha Mestra (estrutura pronta):** O projeto já inclui as rotinas de criação, validação e autenticação de senha mestra (`pass.txt`) e cabeçalho do CSV (`inicializa()` em `main.c`), atualmente comentadas para uso direto do menu.

---

## Estrutura do Projeto

```text
Projeto-IP/
├── main.c       # Ponto de entrada, loop principal e menu interativo
├── header.h     # Constantes, criptografia, validação e operações de CRUD
└── deletar.h    # Lógica de comparação de campos e exclusão de registros
```

### Detalhamento dos Arquivos

- **`main.c`**: Controla o fluxo principal da aplicação, exibindo o menu de opções (`1` a `4` e `0` para sair) e direcionando cada operação para as funções correspondentes em `header.h` e `deletar.h`. Também mantém a função `inicializa()` comentada para ativação futura da tela de login por senha mestra.
- **`header.h`**:
  - Define os limites do sistema: `L = 4` colunas, `TAM = 101` (campos de até 100 caracteres + `\0`) e `P = 52` (senha mestra de até 50 caracteres).
  - Implementa utilitários multiplataforma para limpeza de tela (`limpar_tela()`, usando `cls` no Windows e `clear` em sistemas Unix) e pausa de execução (`pausar()`).
  - Contém as funções `criptografar()`, `descriptografar()`, `adicionar_senha()`, `listar_senha()`, `change_pwd()` e as funções de verificação/integridade de arquivos (`ArqExist()`, `CriaArq()`, `ArqValid()`, `ValidarArq()`).
- **`deletar.h`**:
  - Implementa `campo_confere()` e `deletar_senha()` para localizar e excluir registros com segurança sem corromper o alinhamento do arquivo.

---

## Como Funciona Internamente

### 1. Criptografia por Deslocamento ASCII
As funções `criptografar()` e `descriptografar()` aplicam uma cifra de deslocamento sobre os caracteres imprimíveis da tabela ASCII no intervalo de **20 a 126**:
- **Criptografia:** desloca cada caractere **+20 posições** (fazendo *wrap-around* de `126` para `20`), preservando `\n` e `\0`.
- **Descriptografia:** realiza o processo inverso, deslocando **-20 posições** (de `20` para `126`).

### 2. Armazenamento em Largura Fixa (`pass.csv`)
Cada credencial é gravada em uma única linha com 4 campos de tamanho fixo de **100 caracteres** alinhados à esquerda (`%-100s`), separados por vírgula:

```text
<origem (100 chars)>,<username (100 chars)>,<email (100 chars)>,<senha (100 chars)>\n
```

- **Leitura posicional (`listar_senha`):** Como cada campo ocupa exatamente 100 bytes, a leitura é feita por deslocamento fixo (`i * TAM`) em vez de dividir por vírgulas. Isso impede que vírgulas digitadas pelo usuário dentro de senhas ou origens quebrem a estrutura do CSV.
- **Atualização direta (`change_pwd`):** Graças ao tamanho fixo das colunas, a alteração de senha calcula a posição exata da 4ª coluna (`pos + TAM * 3`) via `fseek()` e sobrescreve apenas a senha sem precisar reescrever o restante do arquivo.

### 3. Exclusão Segura em Modo Binário (`deletar.h`)
- **Leitura/escrita binária (`"rb"` / `"wb"`):** Ao criptografar a letra `'q'` (ASCII `113`), o deslocamento `+20` gera o código ASCII `26` (`SUB` / `Ctrl+Z`). No Windows, arquivos abertos em modo texto interpretam o byte `26` como fim de arquivo (`EOF`), interrompendo a leitura prematuramente. O modo binário evita esse problema.
- **Preservação de espaços criptografados (`campo_confere`):** Como a criptografia pode transformar caracteres comuns em espaço (`' '`, ASCII `32` — por exemplo, a letra `'w'`), a comparação verifica o tamanho exato da string criptografada e garante que apenas os bytes restantes até o limite de 100 caracteres sejam espaços de preenchimento (*padding*).
- **Substituição atômica:** Os registros mantidos são gravados em `temp.csv`; ao final, o `pass.csv` original é removido e `temp.csv` é renomeado para `pass.csv`.

---

## Como Compilar e Executar

### Pré-requisitos
- Compilador C (como **GCC** ou **Clang**).

### Compilação

No terminal, dentro da pasta do projeto, execute:

```bash
gcc main.c -o gerenciador
```

### Execução

- **Linux / macOS:**
  ```bash
  ./gerenciador
  ```
- **Windows (CMD ou PowerShell):**
  ```powershell
  gerenciador.exe
  ```

---

## Como Ativar a Senha Mestra (Opcional)

Para exigir uma senha mestra antes de acessar o menu principal:

1. Abra o arquivo `main.c`.
2. Descomente a declaração `void inicializa();`, a chamada `inicializa();` dentro de `main()` e a implementação da função no final do arquivo.
3. Recompile o programa com `gcc main.c -o gerenciador`.

Na primeira execução, o sistema criará automaticamente os arquivos `pass.txt` (para armazenar a senha mestra criptografada) e `pass.csv` (com o cabeçalho `origem,username,email,senha`).

---
Link do projeto no youtube:
https://youtu.be/HTAZnU27gSo
