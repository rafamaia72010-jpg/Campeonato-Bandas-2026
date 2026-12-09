#ifndef INTEGRANTES_H
#define INTEGRANTES_H

#include "estruturas.h"

void cadastrarIntegrante(struct Integrantes cadastroIntegrantes[],
                         int *contadorIntegrantes,
                         struct Banda cadastrosBandas[], int contador);
void listarIntegrantes(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes);
void carregarIntegrantes(struct Integrantes cadastroIntegrantes[], int *contadorIntegrantes);
void buscarIntegrante(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes);
void salvarIntegrantes(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes);
void alterarIntegrante(struct Integrantes cadastroIntegrantes[], int contadorIntegrantes);
void excluirIntegrante(struct Integrantes cadastroIntegrantes[], int *contadorIntegrantes);

#endif
