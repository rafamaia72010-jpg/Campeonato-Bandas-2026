#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "bandas.h"

// Le textos com espacos, remove espacos extras nas pontas e impede campos vazios.
static void lerTextoObrigatorio(const char *mensagem, char destino[], int tamanho) {
    int valido;
    do {
        printf("%s", mensagem);
        if (fgets(destino, tamanho, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }

        // Se a linha for maior que o vetor, descarta o restante para nao atrapalhar a proxima leitura.
        if (strchr(destino, '\n') == NULL && !feof(stdin)) {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            printf("Texto muito longo. Tente novamente.\n");
            destino[0] = '\0';
            continue;
        }

        destino[strcspn(destino, "\r\n")] = '\0';

        // Retira espacos do inicio e do final.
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

// Le um numero inteiro e verifica se a linha inteira contem um valor valido.
static int lerInteiro(const char *mensagem) {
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

// Confere se a identificacao ja esta sendo usada por outra banda.
static int identificacaoExiste(struct Banda bandas[], int quantidade, int id) {
    int i;
    for (i = 0; i < quantidade; i++) {
        if (bandas[i].identificacao == id) {
            return 1;
        }
    }
    return 0;
}

// Cadastra uma banda. A quantidade de integrantes comeca em zero e e calculada pelo sistema.
void cadastrarBanda(struct Banda cadastrosBandas[], int *contador) {
    struct Banda nova;
    int id;

    if (*contador >= 100) {
        printf("\nLimite de bandas atingido!\n");
        return;
    }

    do {
        id = lerInteiro("\nIdentificacao da banda: ");
        if (id <= 0) {
            printf("A identificacao deve ser maior que zero.\n");
        } else if (identificacaoExiste(cadastrosBandas, *contador, id)) {
            printf("\nERRO: Ja existe uma banda com essa identificacao!\n");
        }
    } while (id <= 0 || identificacaoExiste(cadastrosBandas, *contador, id));

    nova.identificacao = id;
    lerTextoObrigatorio("Nome da banda: ", nova.nome, sizeof(nova.nome));
    lerTextoObrigatorio("Cidade: ", nova.cidade, sizeof(nova.cidade));
    lerTextoObrigatorio("Categoria musical: ", nova.categoriaMusical, sizeof(nova.categoriaMusical));
    lerTextoObrigatorio("Categoria etaria: ", nova.categoriaEtaria, sizeof(nova.categoriaEtaria));
    nova.numeroIntegrantes = 0;

    cadastrosBandas[*contador] = nova;
    (*contador)++;
    salvarBandas(cadastrosBandas, *contador);
    printf("\nBanda cadastrada com sucesso!\n");
}

// Mostra os dados de todas as bandas carregadas no sistema.
void listarBandas(struct Banda cadastrosBandas[], int contador) {
    int i;
    if (contador == 0) {
        printf("\nNenhuma banda cadastrada.\n");
        return;
    }

    printf("\n===== BANDAS CADASTRADAS =====\n");
    for (i = 0; i < contador; i++) {
        printf("\nIdentificacao: %d\n", cadastrosBandas[i].identificacao);
        printf("Nome: %s\n", cadastrosBandas[i].nome);
        printf("Cidade: %s\n", cadastrosBandas[i].cidade);
        printf("Categoria musical: %s\n", cadastrosBandas[i].categoriaMusical);
        printf("Categoria etaria: %s\n", cadastrosBandas[i].categoriaEtaria);
        printf("Numero de integrantes cadastrados: %d\n", cadastrosBandas[i].numeroIntegrantes);
    }
}

// Recupera os cadastros de bandas que ficaram salvos em bandas.txt.
void carregarBandas(struct Banda cadastrosBandas[], int *contador) {
    FILE *arquivo = fopen("bandas.txt", "r");
    char linha[300];
    struct Banda banda;

    if (arquivo == NULL) {
        return;
    }

    while (*contador < 100 && fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha, "%d;%49[^;];%49[^;];%49[^;];%49[^;];%d",
                   &banda.identificacao, banda.nome, banda.cidade,
                   banda.categoriaMusical, banda.categoriaEtaria,
                   &banda.numeroIntegrantes) == 6 &&
            banda.identificacao > 0 &&
            !identificacaoExiste(cadastrosBandas, *contador, banda.identificacao)) {
            cadastrosBandas[*contador] = banda;
            (*contador)++;
        }
    }

    fclose(arquivo);
}

// Procura uma banda usando a identificacao informada.
void buscarBanda(struct Banda cadastrosBandas[], int contador) {
    int id = lerInteiro("\nDigite a identificacao da banda: ");
    int i;

    for (i = 0; i < contador; i++) {
        if (cadastrosBandas[i].identificacao == id) {
            printf("\n===== BANDA ENCONTRADA =====\n");
            printf("Identificacao: %d\n", cadastrosBandas[i].identificacao);
            printf("Nome: %s\n", cadastrosBandas[i].nome);
            printf("Cidade: %s\n", cadastrosBandas[i].cidade);
            printf("Categoria musical: %s\n", cadastrosBandas[i].categoriaMusical);
            printf("Categoria etaria: %s\n", cadastrosBandas[i].categoriaEtaria);
            printf("Numero de integrantes cadastrados: %d\n", cadastrosBandas[i].numeroIntegrantes);
            return;
        }
    }
    printf("\nBanda nao encontrada.\n");
}

// Atualiza bandas.txt com a lista atual de bandas.
void salvarBandas(struct Banda cadastrosBandas[], int contador) {
    FILE *arquivo = fopen("bandas.txt", "w");
    int i;

    if (arquivo == NULL) {
        printf("\nErro ao salvar bandas.txt!\n");
        return;
    }

    for (i = 0; i < contador; i++) {
        fprintf(arquivo, "%d;%s;%s;%s;%s;%d\n",
                cadastrosBandas[i].identificacao,
                cadastrosBandas[i].nome,
                cadastrosBandas[i].cidade,
                cadastrosBandas[i].categoriaMusical,
                cadastrosBandas[i].categoriaEtaria,
                cadastrosBandas[i].numeroIntegrantes);
    }
    fclose(arquivo);
}

// Conta quantos integrantes estao vinculados a cada banda e salva os totais atualizados.
void atualizarNumeroIntegrantes(struct Banda bandas[], int quantidadeBandas,
                                struct Integrantes integrantes[], int quantidadeIntegrantes) {
    int i, j;

    for (i = 0; i < quantidadeBandas; i++) {
        bandas[i].numeroIntegrantes = 0;
    }

    for (i = 0; i < quantidadeIntegrantes; i++) {
        for (j = 0; j < quantidadeBandas; j++) {
            if (integrantes[i].identificacaoBanda == bandas[j].identificacao) {
                bandas[j].numeroIntegrantes++;
                break;
            }
        }
    }

    salvarBandas(bandas, quantidadeBandas);
}

// Permite atualizar os dados da banda escolhida, sem alterar sua identificacao.
void alterarBanda(struct Banda cadastrosBandas[], int contador) {
    int id = lerInteiro("\nDigite a identificacao da banda que deseja alterar: ");
    int i;

    for (i = 0; i < contador; i++) {
        if (cadastrosBandas[i].identificacao == id) {
            lerTextoObrigatorio("Novo nome: ", cadastrosBandas[i].nome, sizeof(cadastrosBandas[i].nome));
            lerTextoObrigatorio("Nova cidade: ", cadastrosBandas[i].cidade, sizeof(cadastrosBandas[i].cidade));
            lerTextoObrigatorio("Nova categoria musical: ", cadastrosBandas[i].categoriaMusical,
                                sizeof(cadastrosBandas[i].categoriaMusical));
            lerTextoObrigatorio("Nova categoria etaria: ", cadastrosBandas[i].categoriaEtaria,
                                sizeof(cadastrosBandas[i].categoriaEtaria));

            salvarBandas(cadastrosBandas, contador);
            printf("\nBanda alterada com sucesso!\n");
            return;
        }
    }
    printf("\nBanda nao encontrada.\n");
}

// Antes de excluir, verifica se ainda existem integrantes ou pontuacao ligados a banda.
void excluirBanda(struct Banda cadastrosBandas[], int *contador,
                  struct Integrantes cadastroIntegrantes[], int contadorIntegrantes,
                  struct Pontuacao pontuacoes[], int contadorPontuacoes) {
    int id = lerInteiro("\nDigite a identificacao da banda que deseja excluir: ");
    int i, j;

    for (i = 0; i < *contador; i++) {
        if (cadastrosBandas[i].identificacao == id) {
            for (j = 0; j < contadorIntegrantes; j++) {
                if (cadastroIntegrantes[j].identificacaoBanda == id) {
                    printf("\nNao e possivel excluir esta banda: existem integrantes vinculados a ela.\n");
                    return;
                }
            }

            for (j = 0; j < contadorPontuacoes; j++) {
                if (pontuacoes[j].identificacaoBanda == id) {
                    printf("\nNao e possivel excluir esta banda: existe uma pontuacao registrada para ela.\n");
                    return;
                }
            }

            for (j = i; j < *contador - 1; j++) {
                cadastrosBandas[j] = cadastrosBandas[j + 1];
            }
            (*contador)--;
            salvarBandas(cadastrosBandas, *contador);
            printf("\nBanda excluida com sucesso!\n");
            return;
        }
    }
    printf("\nBanda nao encontrada.\n");
}


