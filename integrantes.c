#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "integrantes.h"

// Le textos com espacos e nao permite que um campo fique vazio.
static void lerTextoIntegrante(const char *mensagem, char destino[], int tamanho) {
    int valido;
    do {
        printf("%s", mensagem);
        if (fgets(destino, tamanho, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }

        if (strchr(destino, '\n') == NULL && !feof(stdin)) {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            printf("Texto muito longo. Tente novamente.\n");
            destino[0] = '\0';
            continue;
        }

        destino[strcspn(destino, "\r\n")] = '\0';
        char *inicio = destino;
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }
        if (inicio != destino) {
            memmove(destino, inicio, strlen(inicio) + 1);
        }
        while (destino[0] != '\0' && isspace((unsigned char)destino[strlen(destino) - 1])) {
            destino[strlen(destino) - 1] = '\0';
        }

        valido = destino[0] != '\0' && strchr(destino, ';') == NULL;
        if (!valido) {
            printf("O campo nao pode ficar vazio nem conter ponto e virgula. Tente novamente.\n");
        }
    } while (!valido);
}

// Le um inteiro e pede novamente quando a entrada nao e valida.
static int lerInteiroIntegrante(const char *mensagem) {
    char linha[100];
    char *fim;
    long valor;

    while (1) {
        printf("%s", mensagem);
        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return 0;
        }
        if (strchr(linha, '\n') == NULL && !feof(stdin)) {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            printf("Valor invalido. Tente novamente.\n");
            continue;
        }

        valor = strtol(linha, &fim, 10);
        while (isspace((unsigned char)*fim)) {
            fim++;
        }
        if (fim != linha && *fim == '\0' && valor >= -2147483647L - 1 && valor <= 2147483647L) {
            return (int)valor;
        }
        printf("Valor invalido. Digite um numero inteiro.\n");
    }
}

// Verifica se a identificacao informada pertence a uma banda cadastrada.
static int bandaExiste(struct Banda bandas[], int quantidade, int id) {
    int i;
    for (i = 0; i < quantidade; i++) {
        if (bandas[i].identificacao == id) {
            return 1;
        }
    }
    return 0;
}

// Confere se a identificacao de integrante ja esta sendo usada.
static int identificacaoIntegranteExiste(struct Integrantes integrantes[], int quantidade, int id) {
    int i;
    for (i = 0; i < quantidade; i++) {
        if (integrantes[i].identificacao == id) {
            return 1;
        }
    }
    return 0;
}

// Gera a proxima identificacao livre para diferenciar integrantes com o mesmo nome.
static int proximaIdentificacaoIntegrante(struct Integrantes integrantes[], int quantidade) {
    int maior = 0;
    int i;
    for (i = 0; i < quantidade; i++) {
        if (integrantes[i].identificacao > maior) {
            maior = integrantes[i].identificacao;
        }
    }
    return maior + 1;
}

// Cadastra o integrante e faz o vinculo com uma banda existente.
void cadastrarIntegrante(struct Integrantes cadastroIntegrantes[],
                         int *contadorIntegrantes,
                         struct Banda cadastrosBandas[], int contador) {
    struct Integrantes novo;
    int id;

    if (*contadorIntegrantes >= 100) {
        printf("\nLimite de integrantes atingido!\n");
        return;
    }

    if (contador == 0) {
        printf("\nCadastre uma banda antes de cadastrar integrantes.\n");
        return;
    }

    lerTextoIntegrante("\nNome do integrante: ", novo.nome, sizeof(novo.nome));

    do {
        novo.idade = lerInteiroIntegrante("Idade: ");
        if (novo.idade <= 0) {
            printf("A idade deve ser maior que zero.\n");
        }
    } while (novo.idade <= 0);

    lerTextoIntegrante("Instrumento: ", novo.instrumento, sizeof(novo.instrumento));

    printf("\nBandas cadastradas:\n");
    for (int i = 0; i < contador; i++) {
        printf("Identificacao: %d | %s\n", cadastrosBandas[i].identificacao, cadastrosBandas[i].nome);
    }

    do {
        id = lerInteiroIntegrante("Identificacao da banda: ");
        if (!bandaExiste(cadastrosBandas, contador, id)) {
            printf("Nao existe banda cadastrada com essa identificacao. Tente novamente.\n");
        }
    } while (!bandaExiste(cadastrosBandas, contador, id));

    novo.identificacaoBanda = id;
    novo.identificacao = proximaIdentificacaoIntegrante(cadastroIntegrantes, *contadorIntegrantes);
    cadastroIntegrantes[*contadorIntegrantes] = novo;
    (*contadorIntegrantes)++;
    salvarIntegrantes(cadastroIntegrantes, *contadorIntegrantes);

    printf("\nIntegrante cadastrado com sucesso!\n");
    printf("Identificacao do integrante: %d\n", novo.identificacao);
}

// Apresenta os dados de todos os integrantes cadastrados.
void listarIntegrantes(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes) {
    int i;
    if (contadorIntegrantes == 0) {
        printf("\nNenhum integrante cadastrado.\n");
        return;
    }

    printf("\n===== INTEGRANTES CADASTRADOS =====\n");
    for (i = 0; i < contadorIntegrantes; i++) {
        printf("\nIdentificacao: %d\n", cadastroIntegrantes[i].identificacao);
        printf("Nome: %s\n", cadastroIntegrantes[i].nome);
        printf("Idade: %d\n", cadastroIntegrantes[i].idade);
        printf("Instrumento: %s\n", cadastroIntegrantes[i].instrumento);
        printf("Identificacao da banda: %d\n", cadastroIntegrantes[i].identificacaoBanda);
    }
}

// Carrega integrantes. Tambem aceita o formato antigo do arquivo, que ainda nao tinha ID.
void carregarIntegrantes(struct Integrantes cadastroIntegrantes[], int *contadorIntegrantes) {
    FILE *arquivo = fopen("integrantes.txt", "r");
    char linha[256];
    struct Integrantes integrante;
    int arquivoPrecisouAtualizar = 0;

    if (arquivo == NULL) {
        return;
    }

    while (*contadorIntegrantes < 100 && fgets(linha, sizeof(linha), arquivo) != NULL) {
        int campos = sscanf(linha, "%d;%49[^;];%d;%49[^;];%d",
                             &integrante.identificacao, integrante.nome,
                             &integrante.idade, integrante.instrumento,
                             &integrante.identificacaoBanda);

        if (campos != 5) {
            // Formato anterior: nome;idade;instrumento;identificacaoDaBanda.
            campos = sscanf(linha, "%49[^;];%d;%49[^;];%d",
                            integrante.nome, &integrante.idade,
                            integrante.instrumento, &integrante.identificacaoBanda);
            if (campos != 4) {
                continue;
            }
            integrante.identificacao = proximaIdentificacaoIntegrante(cadastroIntegrantes, *contadorIntegrantes);
            arquivoPrecisouAtualizar = 1;
        }

        if (integrante.identificacao <= 0 ||
            identificacaoIntegranteExiste(cadastroIntegrantes, *contadorIntegrantes, integrante.identificacao)) {
            integrante.identificacao = proximaIdentificacaoIntegrante(cadastroIntegrantes, *contadorIntegrantes);
            arquivoPrecisouAtualizar = 1;
        }

        cadastroIntegrantes[*contadorIntegrantes] = integrante;
        (*contadorIntegrantes)++;
    }

    fclose(arquivo);

    // Converte o arquivo antigo para o novo formato com identificacao individual.
    if (arquivoPrecisouAtualizar) {
        salvarIntegrantes(cadastroIntegrantes, *contadorIntegrantes);
    }
}

// Procura um integrante pela identificacao individual, que nao se repete.
void buscarIntegrante(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes) {
    int id;
    int i;

    if (contadorIntegrantes == 0) {
        printf("\nNenhum integrante cadastrado.\n");
        return;
    }

    id = lerInteiroIntegrante("\nDigite a identificacao do integrante: ");
    for (i = 0; i < contadorIntegrantes; i++) {
        if (cadastroIntegrantes[i].identificacao == id) {
            printf("\n===== INTEGRANTE ENCONTRADO =====\n");
            printf("Identificacao: %d\n", cadastroIntegrantes[i].identificacao);
            printf("Nome: %s\n", cadastroIntegrantes[i].nome);
            printf("Idade: %d\n", cadastroIntegrantes[i].idade);
            printf("Instrumento: %s\n", cadastroIntegrantes[i].instrumento);
            printf("Identificacao da banda: %d\n", cadastroIntegrantes[i].identificacaoBanda);
            return;
        }
    }
    printf("\nIntegrante nao encontrado.\n");
}

// Regrava integrantes.txt com os dados atuais e a identificacao individual.
void salvarIntegrantes(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes) {
    FILE *arquivo = fopen("integrantes.txt", "w");
    int i;

    if (arquivo == NULL) {
        printf("\nErro ao salvar integrantes.txt!\n");
        return;
    }

    for (i = 0; i < contadorIntegrantes; i++) {
        fprintf(arquivo, "%d;%s;%d;%s;%d\n",
                cadastroIntegrantes[i].identificacao,
                cadastroIntegrantes[i].nome,
                cadastroIntegrantes[i].idade,
                cadastroIntegrantes[i].instrumento,
                cadastroIntegrantes[i].identificacaoBanda);
    }
    fclose(arquivo);
}

// Permite corrigir os dados do integrante encontrado pela identificacao individual.
void alterarIntegrante(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes) {
    int id;
    int i;

    if (contadorIntegrantes == 0) {
        printf("\nNenhum integrante cadastrado.\n");
        return;
    }

    id = lerInteiroIntegrante("\nDigite a identificacao do integrante que deseja alterar: ");
    for (i = 0; i < contadorIntegrantes; i++) {
        if (cadastroIntegrantes[i].identificacao == id) {
            lerTextoIntegrante("Novo nome: ", cadastroIntegrantes[i].nome,
                               sizeof(cadastroIntegrantes[i].nome));

            do {
                cadastroIntegrantes[i].idade = lerInteiroIntegrante("Nova idade: ");
                if (cadastroIntegrantes[i].idade <= 0) {
                    printf("A idade deve ser maior que zero.\n");
                }
            } while (cadastroIntegrantes[i].idade <= 0);

            lerTextoIntegrante("Novo instrumento: ", cadastroIntegrantes[i].instrumento,
                               sizeof(cadastroIntegrantes[i].instrumento));

            salvarIntegrantes(cadastroIntegrantes, contadorIntegrantes);
            printf("\nIntegrante alterado com sucesso!\n");
            return;
        }
    }
    printf("\nIntegrante nao encontrado.\n");
}

// Remove o integrante escolhido pelo ID e salva a lista atualizada no arquivo.
void excluirIntegrante(struct Integrantes cadastroIntegrantes[], int *contadorIntegrantes) {
    int id;
    int i, j;

    if (*contadorIntegrantes == 0) {
        printf("\nNenhum integrante cadastrado.\n");
        return;
    }

    id = lerInteiroIntegrante("\nDigite a identificacao do integrante que deseja excluir: ");
    for (i = 0; i < *contadorIntegrantes; i++) {
        if (cadastroIntegrantes[i].identificacao == id) {
            for (j = i; j < *contadorIntegrantes - 1; j++) {
                cadastroIntegrantes[j] = cadastroIntegrantes[j + 1];
            }
            (*contadorIntegrantes)--;
            salvarIntegrantes(cadastroIntegrantes, *contadorIntegrantes);
            printf("\nIntegrante excluido com sucesso!\n");
            return;
        }
    }
    printf("\nIntegrante nao encontrado.\n");
}

