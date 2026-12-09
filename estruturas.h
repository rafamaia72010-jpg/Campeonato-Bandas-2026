#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

struct Banda {
    int identificacao;
    char nome[50];
    char cidade[50];
    char categoriaMusical[50];
    char categoriaEtaria[50];
    int numeroIntegrantes;
};

struct Integrantes {
    int identificacao;
    char nome[50];
    int idade;
    char instrumento[50];
    int identificacaoBanda;
};

struct Pontuacao {
    int identificacaoBanda;
    float musicalidade;
    float marcha;
    float sincronismo;
    float apresentacaoVisual;
    float tecnica;
    float total;
};

#endif
