#include <stdio.h>
#include <string.h>

#define TAMANHO_MAXIMO 10

typedef struct {
    char nome[50];
    int idade;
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

    if (p.idade > 65) {
        int i = f->fim;
        
        while (i > f->inicio && f->dados[i - 1].idade <= 65) {
            f->dados[i] = f->dados[i - 1];
            i--;
        }

        f->dados[i] = p;
    } else {
        
        f->dados[f->fim] = p;
    }

    f->fim++;
    f->total++;
    return 1;
}

int desenfileirar(Fila *f, Pessoa *p) {
    if (f->total == 0) {
        return 0; // Fila vazia
    }
    *p = f->dados[f->inicio];
    f->inicio++;
    f->total--;
    return 1;
}

int main() {
    Fila filaAtendimento;
    inicializarFila(&filaAtendimento);

    Pessoa p1 = {"Joao", 25};
    Pessoa p2 = {"Maria", 34};
    Pessoa p3 = {"Pedro", 41};
    Pessoa p4 = {"Ana", 19};
    Pessoa p5 = {"Sr. Carlos", 72}; // Prioritário entrando por último!

    printf("--- ENTRADA DE PESSOAS NA FILA ---\n");
    
    enfileirar(&filaAtendimento, p1);
    printf("%s (%d anos) chegou.\n", p1.nome, p1.idade);
    
    enfileirar(&filaAtendimento, p2);
    printf("%s (%d anos) chegou.\n", p2.nome, p2.idade);
    
    enfileirar(&filaAtendimento, p3);
    printf("%s (%d anos) chegou.\n", p3.nome, p3.idade);
    
    enfileirar(&filaAtendimento, p4);
    printf("%s (%d anos) chegou.\n", p4.nome, p4.idade);
    
    enfileirar(&filaAtendimento, p5);
    printf("%s (%d anos) chegou e foi reorganizado pela prioridade.\n", p5.nome, p5.idade);

    printf("\n--- INICIANDO OS ATENDIMENTOS ---\n");
    
    Pessoa pessoaAtual;

    while (desenfileirar(&filaAtendimento, &pessoaAtual)) {
        printf("Chamando para o atendimento: %s (%d anos)", pessoaAtual.nome, pessoaAtual.idade);
        
        if (pessoaAtual.idade > 65) {
            printf(" -> [ATENDIMENTO PRIORITARIO]");
        }
        printf("\n");
    }

    printf("\nFila vazia. Atendimentos encerrados.\n");

    return 0;
}