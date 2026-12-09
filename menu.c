#include <stdio.h>
#include "menu.h"
#include "estruturas.h"
#include "bandas.h"
#include "integrantes.h"
#include "pontuacoes.h"

void executarMenu(void) {
    // Vetores que guardam os dados enquanto o programa esta em execucao.
    struct Banda cadastrosBandas[100];
    int contador = 0;

    struct Integrantes cadastroIntegrantes[100];
    int contadorIntegrantes = 0;

    struct Pontuacao pontuacoes[100];
    int contadorPontuacoes = 0;

    int opcao;

    // Recupera os dados salvos na ultima utilizacao do programa.
    carregarBandas(cadastrosBandas, &contador);
    carregarIntegrantes(cadastroIntegrantes, &contadorIntegrantes);
    carregarPontuacoes(pontuacoes, &contadorPontuacoes);

    // Recalcula a quantidade de integrantes para corrigir qualquer total desatualizado.
    atualizarNumeroIntegrantes(cadastrosBandas, contador,
                               cadastroIntegrantes, contadorIntegrantes);

    do {
        printf("\n==== CAMPEONATO DE BANDAS E FANFARRAS 2026 ====\n");
        printf(" 1 - Cadastrar banda/fanfarra\n");
        printf(" 2 - Cadastrar integrante\n");
        printf(" 3 - Listar bandas/fanfarras\n");
        printf(" 4 - Listar integrantes\n");
        printf(" 5 - Buscar banda/fanfarra\n");
        printf(" 6 - Buscar integrante\n");
        printf(" 7 - Alterar banda/fanfarra\n");
        printf(" 8 - Alterar integrante\n");
        printf(" 9 - Excluir banda/fanfarra\n");
        printf("10 - Excluir integrante\n");
        printf("11 - Registrar pontuacao\n");
        printf("12 - Exibir classificacao e vencedores\n");
        printf(" 0 - Sair\n");

        printf("\nEscolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            opcao = -1;
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
        }

        switch (opcao) {
            case 1:
                cadastrarBanda(cadastrosBandas, &contador);
                break;
            case 2:
                cadastrarIntegrante(cadastroIntegrantes, &contadorIntegrantes,
                                    cadastrosBandas, contador);
                atualizarNumeroIntegrantes(cadastrosBandas, contador,
                                           cadastroIntegrantes, contadorIntegrantes);
                break;
            case 3:
                listarBandas(cadastrosBandas, contador);
                break;
            case 4:
                listarIntegrantes(cadastroIntegrantes, contadorIntegrantes);
                break;
            case 5:
                buscarBanda(cadastrosBandas, contador);
                break;
            case 6:
                buscarIntegrante(cadastroIntegrantes, contadorIntegrantes);
                break;
            case 7:
                alterarBanda(cadastrosBandas, contador);
                break;
            case 8:
                alterarIntegrante(cadastroIntegrantes, contadorIntegrantes);
                break;
            case 9:
                excluirBanda(cadastrosBandas, &contador,
                             cadastroIntegrantes, contadorIntegrantes,
                             pontuacoes, contadorPontuacoes);
                break;
            case 10:
                excluirIntegrante(cadastroIntegrantes, &contadorIntegrantes);
                atualizarNumeroIntegrantes(cadastrosBandas, contador,
                                           cadastroIntegrantes, contadorIntegrantes);
                break;
            case 11:
                registrarPontuacao(pontuacoes, &contadorPontuacoes,
                                   cadastrosBandas, contador);
                break;
            case 12:
                exibirClassificacao(pontuacoes, contadorPontuacoes,
                                    cadastrosBandas, contador);
                break;
            case 0:
                printf("\nEncerrando o programa...\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);
}

