#include <stdio.h>
#include <string.h>
#include "pontuacoes.h"

// Le a identificacao da banda e evita continuar com uma entrada que nao seja inteira.
static int lerInteiroPontuacao(const char *mensagem) {
    char linha[100];
    int valor;
    while (1) {
        printf("%s", mensagem);
        if (fgets(linha, sizeof(linha), stdin) != NULL &&
            sscanf(linha, "%d", &valor) == 1) {
            return valor;
        }
        printf("Valor invalido. Tente novamente.\n");
    }
}

// So aceita notas entre 0 e 10, que e o intervalo definido para a avaliacao.
static float lerNota(const char *mensagem) {
    char linha[100];
    float nota;
    char extra;
    while (1) {
        printf("%s", mensagem);
        if (fgets(linha, sizeof(linha), stdin) != NULL &&
            sscanf(linha, "%f %c", &nota, &extra) == 1) {
            if (nota >= 0.0f && nota <= 10.0f) {
                return nota;
            }
        }
        printf("Nota invalida. Informe um valor entre 0 e 10.\n");
    }
}

// Retorna a posicao da banda no vetor; quando nao encontra, retorna -1.
static int buscarIndiceBanda(struct Banda bandas[], int quantidade, int id) {
    int i;
    for (i = 0; i < quantidade; i++) {
        if (bandas[i].identificacao == id) {
            return i;
        }
    }
    return -1;
}

// Compara duas pontuacoes seguindo a ordem dos criterios de desempate.
// Retorna 1 se a primeira pontuacao deve ficar antes, -1 se deve ficar depois
// e 0 quando as duas bandas continuam empatadas.
// A ordem e: total, tecnica e, por ultimo, musicalidade.
static int compararPontuacoes(const struct Pontuacao *a, const struct Pontuacao *b) {
    if (a->total > b->total) {
        return 1;
    }
    if (a->total < b->total) {
        return -1;
    }

    if (a->tecnica > b->tecnica) {
        return 1;
    }
    if (a->tecnica < b->tecnica) {
        return -1;
    }

    if (a->musicalidade > b->musicalidade) {
        return 1;
    }
    if (a->musicalidade < b->musicalidade) {
        return -1;
    }

    return 0;
}

// Guarda as notas e o total de cada banda em pontuacoes.txt.
void salvarPontuacoes(struct Pontuacao pontuacoes[], int contadorPontuacoes) {
    FILE *arquivo = fopen("pontuacoes.txt", "w");
    int i;

    if (arquivo == NULL) {
        printf("\nErro ao salvar pontuacoes.txt!\n");
        return;
    }

    for (i = 0; i < contadorPontuacoes; i++) {
        fprintf(arquivo, "%d;%.2f;%.2f;%.2f;%.2f;%.2f;%.2f\n",
                pontuacoes[i].identificacaoBanda,
                pontuacoes[i].musicalidade,
                pontuacoes[i].marcha,
                pontuacoes[i].sincronismo,
                pontuacoes[i].apresentacaoVisual,
                pontuacoes[i].tecnica,
                pontuacoes[i].total);
    }
    fclose(arquivo);
}

// Recupera as pontuacoes salvas e evita carregar duas notas para a mesma banda.
void carregarPontuacoes(struct Pontuacao pontuacoes[], int *contadorPontuacoes) {
    FILE *arquivo = fopen("pontuacoes.txt", "r");
    struct Pontuacao p;
    int i, repetida;

    if (arquivo == NULL) {
        return;
    }

    while (*contadorPontuacoes < 100 &&
           fscanf(arquivo, "%d;%f;%f;%f;%f;%f;%f\n",
                  &p.identificacaoBanda, &p.musicalidade, &p.marcha,
                  &p.sincronismo, &p.apresentacaoVisual, &p.tecnica,
                  &p.total) == 7) {
        repetida = 0;
        for (i = 0; i < *contadorPontuacoes; i++) {
            if (pontuacoes[i].identificacaoBanda == p.identificacaoBanda) {
                repetida = 1;
                break;
            }
        }
        if (!repetida) {
            pontuacoes[*contadorPontuacoes] = p;
            (*contadorPontuacoes)++;
        }
    }
    fclose(arquivo);
}

// Registra as cinco notas da banda e calcula a pontuacao total.
void registrarPontuacao(struct Pontuacao pontuacoes[],
                        int *contadorPontuacoes,
                        struct Banda cadastrosBandas[],
                        int contador) {
    struct Pontuacao nova;
    int id, indice, i;

    if (*contadorPontuacoes >= 100) {
        printf("\nLimite de pontuacoes atingido!\n");
        return;
    }
    if (contador == 0) {
        printf("\nNenhuma banda cadastrada.\n");
        return;
    }

    printf("\n==== REGISTRAR PONTUACAO ====\n");
    printf("\nBandas cadastradas:\n");
    for (i = 0; i < contador; i++) {
        printf("\nIdentificacao: %d\n", cadastrosBandas[i].identificacao);
        printf("Nome: %s\n", cadastrosBandas[i].nome);
        printf("Categoria musical: %s\n", cadastrosBandas[i].categoriaMusical);
        printf("Categoria etaria: %s\n", cadastrosBandas[i].categoriaEtaria);
    }

    id = lerInteiroPontuacao("\nDigite a identificacao da banda: ");
    indice = buscarIndiceBanda(cadastrosBandas, contador, id);
    if (indice == -1) {
        printf("\nBanda nao encontrada.\n");
        return;
    }

    for (i = 0; i < *contadorPontuacoes; i++) {
        if (pontuacoes[i].identificacaoBanda == id) {
            printf("\nEsta banda ja possui uma pontuacao registrada!\n");
            return;
        }
    }

    printf("\nBanda: %s\n", cadastrosBandas[indice].nome);
    printf("Categoria musical: %s\n", cadastrosBandas[indice].categoriaMusical);
    printf("Categoria etaria: %s\n", cadastrosBandas[indice].categoriaEtaria);
    printf("\n==== CRITERIOS DE AVALIACAO ====\n");
    printf("Cada criterio recebe uma nota de 0 a 10.\n\n");

    nova.identificacaoBanda = id;
    nova.musicalidade = lerNota("Musicalidade: ");
    nova.marcha = lerNota("Marcha: ");
    nova.sincronismo = lerNota("Sincronismo: ");
    nova.apresentacaoVisual = lerNota("Apresentacao visual: ");
    nova.tecnica = lerNota("Tecnica: ");
    nova.total = nova.musicalidade + nova.marcha + nova.sincronismo +
                 nova.apresentacaoVisual + nova.tecnica;

    pontuacoes[*contadorPontuacoes] = nova;
    (*contadorPontuacoes)++;
    salvarPontuacoes(pontuacoes, *contadorPontuacoes);

    printf("\nPontuacao registrada com sucesso!\n");
    printf("Total: %.2f pontos\n", nova.total);
}

// Agrupa as bandas pelas categorias e mostra a classificacao de cada grupo.
void exibirClassificacao(struct Pontuacao pontuacoes[],
                         int contadorPontuacoes,
                         struct Banda cadastrosBandas[],
                         int contador) {
    int processada[100] = {0};
    int indices[100];
    int quantidade, i, j, k, indiceBanda;
    int posicao;
    char categoriaMusical[50];
    char categoriaEtaria[50];

    if (contadorPontuacoes == 0) {
        printf("\nNenhuma pontuacao registrada.\n");
        return;
    }

    for (i = 0; i < contadorPontuacoes; i++) {
        if (processada[i]) {
            continue;
        }

        indiceBanda = buscarIndiceBanda(cadastrosBandas, contador,
                                        pontuacoes[i].identificacaoBanda);
        if (indiceBanda == -1) {
            processada[i] = 1;
            continue;
        }

        strcpy(categoriaMusical, cadastrosBandas[indiceBanda].categoriaMusical);
        strcpy(categoriaEtaria, cadastrosBandas[indiceBanda].categoriaEtaria);
        quantidade = 0;

        for (j = i; j < contadorPontuacoes; j++) {
            if (processada[j]) {
                continue;
            }
            indiceBanda = buscarIndiceBanda(cadastrosBandas, contador,
                                            pontuacoes[j].identificacaoBanda);
            if (indiceBanda != -1 &&
                strcmp(cadastrosBandas[indiceBanda].categoriaMusical, categoriaMusical) == 0 &&
                strcmp(cadastrosBandas[indiceBanda].categoriaEtaria, categoriaEtaria) == 0) {
                indices[quantidade++] = j;
                processada[j] = 1;
            }
        }

        // Ordena pelo total. Se houver empate, usa tecnica e depois musicalidade.
        for (j = 0; j < quantidade - 1; j++) {
            for (k = j + 1; k < quantidade; k++) {
                if (compararPontuacoes(&pontuacoes[indices[k]],
                                       &pontuacoes[indices[j]]) > 0) {
                    int auxiliar = indices[j];
                    indices[j] = indices[k];
                    indices[k] = auxiliar;
                }
            }
        }

        printf("\n====================================\n");
        printf("CATEGORIA MUSICAL: %s\n", categoriaMusical);
        printf("CATEGORIA ETARIA: %s\n", categoriaEtaria);
        printf("====================================\n");

        posicao = 1;
        for (j = 0; j < quantidade; j++) {
            int indiceAtual = indices[j];
            int idAtual = pontuacoes[indiceAtual].identificacaoBanda;
            int b;

            // A colocacao so permanece empatada quando os tres criterios sao iguais.
            if (j > 0 &&
                compararPontuacoes(&pontuacoes[indiceAtual],
                                   &pontuacoes[indices[j - 1]]) != 0) {
                posicao = j + 1;
            }
            for (b = 0; b < contador; b++) {
                if (cadastrosBandas[b].identificacao == idAtual) {
                    printf("%d lugar - %s | %.2f pontos | Tecnica: %.2f | Musicalidade: %.2f\n",
                           posicao, cadastrosBandas[b].nome,
                           pontuacoes[indiceAtual].total,
                           pontuacoes[indiceAtual].tecnica,
                           pontuacoes[indiceAtual].musicalidade);
                    break;
                }
            }
        }

        if (quantidade > 0) {
            int indiceMelhor = indices[0];
            printf("\nVENCEDORA(S) DA CLASSIFICACAO:\n");
            for (j = 0; j < quantidade; j++) {
                int idAtual;
                // So ha mais de uma vencedora se total, tecnica e musicalidade empatarem.
                if (compararPontuacoes(&pontuacoes[indices[j]],
                                       &pontuacoes[indiceMelhor]) != 0) {
                    break;
                }
                idAtual = pontuacoes[indices[j]].identificacaoBanda;
                for (k = 0; k < contador; k++) {
                    if (cadastrosBandas[k].identificacao == idAtual) {
                        printf("- %s (%.2f pontos)\n",
                               cadastrosBandas[k].nome,
                               pontuacoes[indiceMelhor].total);
                        break;
                    }
                }
            }
        }
    }
}
