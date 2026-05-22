#include <stdio.h>
#include <string.h>

#define TAMANHO_MAXIMO 10

// 1. Definir pessoa
typedef struct {
    char nome[50];
    char cpf[15];
    char data_nascimento[11]; // Formato DD/MM/AAAA
    char motivo[20];          // "Reclamar" ou "Elogiar"
} Pessoa;

typedef struct {
    Pessoa dados[TAMANHO_MAXIMO];
    int inicio;
    int fim;
    int total;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int enfileirar(Fila *f, Pessoa p) {
    if (f->total == TAMANHO_MAXIMO) {
        return 0; // Fila cheia
    }
    f->dados[f->fim] = p;
    f->fim = (f->fim + 1) % TAMANHO_MAXIMO;
    f->total++;
    return 1;
}

int desenfileirar(Fila *f, Pessoa *p) {
    if (f->total == 0) {
        return 0; // Fila vazia
    }
    *p = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % TAMANHO_MAXIMO;
    f->total--;
    return 1;
}

int main() {
    Fila filaAtendimento;
    inicializarFila(&filaAtendimento);

    Pessoa p1 = {"Ana", "111.111.111-11", "01/01/1990", "Reclamar"};
    Pessoa p2 = {"Carlos", "222.222.222-22", "15/05/1985", "Elogiar"};
    Pessoa p3 = {"Beatriz", "333.333.333-33", "20/10/1992", "Reclamar"};
    Pessoa p4 = {"Daniel", "444.444.444-44", "05/12/1980", "Reclamar"};
    Pessoa p5 = {"Eduarda", "555.555.555-55", "30/03/2000", "Elogiar"};

    enfileirar(&filaAtendimento, p1);
    enfileirar(&filaAtendimento, p2);
    enfileirar(&filaAtendimento, p3);
    enfileirar(&filaAtendimento, p4);
    enfileirar(&filaAtendimento, p5);

    int qtdReclamar = 0;
    int qtdElogiar = 0;
    Pessoa pessoaAtual;


    while (desenfileirar(&filaAtendimento, &pessoaAtual)) {
        if (strcmp(pessoaAtual.motivo, "Reclamar") == 0) {
            qtdReclamar++;
        } else if (strcmp(pessoaAtual.motivo, "Elogiar") == 0) {
            qtdElogiar++;
        }
    }

    printf("\n--- RESULTADO DO ATENDIMENTO ---\n");
    if (qtdElogiar <= qtdReclamar) {
        printf("Na fila de hoje tivemos %d pessoas para elogiar e %d pessoas que vieram reclamar.\n", qtdElogiar, qtdReclamar);
    } else {
        printf("Na fila de hoje tivemos %d pessoas que vieram reclamar e %d pessoas para elogiar.\n", qtdReclamar, qtdElogiar);
    }

    return 0;
}