#ifndef PONTUACOES_H
#define PONTUACOES_H

#include "estruturas.h"

void registrarPontuacao(struct Pontuacao pontuacoes[],
                        int *contadorPontuacoes,
                        struct Banda cadastrosBandas[],
                        int contador);
void salvarPontuacoes(struct Pontuacao pontuacoes[], int contadorPontuacoes);
void carregarPontuacoes(struct Pontuacao pontuacoes[], int *contadorPontuacoes);
void exibirClassificacao(struct Pontuacao pontuacoes[],
                         int contadorPontuacoes,
                         struct Banda cadastrosBandas[],
                         int contador);

#endif
