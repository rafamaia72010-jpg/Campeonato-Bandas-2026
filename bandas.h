#ifndef BANDAS_H
#define BANDAS_H

#include "estruturas.h"

void cadastrarBanda(struct Banda cadastrosBandas[], int *contador);
void listarBandas(struct Banda cadastrosBandas[], int contador);
void carregarBandas(struct Banda cadastrosBandas[], int *contador);
void buscarBanda(struct Banda cadastrosBandas[], int contador);
void alterarBanda(struct Banda cadastrosBandas[], int contador);
void salvarBandas(struct Banda cadastrosBandas[], int contador);
void atualizarNumeroIntegrantes(struct Banda bandas[], int quantidadeBandas,
                                struct Integrantes integrantes[], int quantidadeIntegrantes);
void excluirBanda(struct Banda cadastrosBandas[], int *contador,
                  struct Integrantes cadastroIntegrantes[], int contadorIntegrantes,
                  struct Pontuacao pontuacoes[], int contadorPontuacoes);

#endif
