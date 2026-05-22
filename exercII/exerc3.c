#include <stdio.h>
#include <string.h>

#define TAMANHO_MAXIMO 10

typedef struct {
    int codigo_processo;
    char nome_arquivo[50];
    int tamanho_bytes;
} Documento;

typedef struct {
    Documento dados[TAMANHO_MAXIMO];
    int inicio;
    int fim;
    int total;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int enfileirar(Fila *f, Documento d) {
    if (f->total == TAMANHO_MAXIMO) {
        return 0; // Fila cheia
    }
    f->dados[f->fim] = d;
    f->fim = (f->fim + 1) % TAMANHO_MAXIMO;
    f->total++;
    return 1;
}

int desenfileirar(Fila *f, Documento *d) {
    if (f->total == 0) {
        return 0; // Fila vazia
    }
    *d = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % TAMANHO_MAXIMO;
    f->total--;
    return 1;
}

int main() {
    Fila filaImpressora;
    inicializarFila(&filaImpressora);

    Documento doc1 = {101, "trabalho_faculdade.pdf", 2500400};
    Documento doc2 = {102, "foto_ferias.png", 5400200};
    Documento doc3 = {103, "relatorio_mensal.docx", 102400};
    Documento doc4 = {104, "planilha_gastos.xlsx", 512000};
    Documento doc5 = {105, "comprovante_pagamento.pdf", 45000};

    printf("--- ENVIANDO PARA A IMPRESSORA ---\n");
    
    enfileirar(&filaImpressora, doc1);
    printf("Documento '%s' adicionado a fila.\n", doc1.nome_arquivo);
    
    enfileirar(&filaImpressora, doc2);
    printf("Documento '%s' adicionado a fila.\n", doc2.nome_arquivo);
    
    enfileirar(&filaImpressora, doc3);
    printf("Documento '%s' adicionado a fila.\n", doc3.nome_arquivo);
    
    enfileirar(&filaImpressora, doc4);
    printf("Documento '%s' adicionado a fila.\n", doc4.nome_arquivo);
    
    enfileirar(&filaImpressora, doc5);
    printf("Documento '%s' adicionado a fila.\n", doc5.nome_arquivo);

    printf("\n--- INICIANDO IMPRESSAO ---\n");
    
    Documento docAtual;

    while (desenfileirar(&filaImpressora, &docAtual)) {
        printf("Imprimindo Processo #%d...\n", docAtual.codigo_processo);
        printf(" -> Arquivo: %s\n", docAtual.nome_arquivo);
        printf(" -> Tamanho: %d bytes\n\n", docAtual.tamanho_bytes);
    }

    printf("Fila de impressao finalizada. Todos os documentos foram impressos.\n");

    return 0;
}