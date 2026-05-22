#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_MAXIMO 10


typedef struct {
    char nome[50];
    int tempo_atendimento; // Tempo em minutos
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
    Fila filaBanco;
    inicializarFila(&filaBanco);

    srand(time(NULL));

    char nomes[5][50] = {"Lucas", "Mariana", "Pedro", "Juliana", "Roberto"};
    
    printf("--- ENTRANDO NA FILA ---\n");
    for (int i = 0; i < 5; i++) {
        Pessoa p;
        strcpy(p.nome, nomes[i]);
        p.tempo_atendimento = (rand() % 13) + 3; 
        
        enfileirar(&filaBanco, p);
        printf("%s entrou na fila (Tempo previsto: %d min).\n", p.nome, p.tempo_atendimento);
    }

    printf("\n--- INICIANDO ATENDIMENTOS ---\n");
    
    int somaTempo = 0;
    int quantidadePessoas = 0;
    Pessoa pessoaAtual;

    while (desenfileirar(&filaBanco, &pessoaAtual)) {
        printf("Atendendo %s... levou %d minutos.\n", pessoaAtual.nome, pessoaAtual.tempo_atendimento);
        somaTempo += pessoaAtual.tempo_atendimento;
        quantidadePessoas++;
    }

    float media = (float)somaTempo / quantidadePessoas;

    printf("\n--- RELATORIO DE ATENDIMENTO ---\n");
    printf("Total de pessoas atendidas: %d\n", quantidadePessoas);
    printf("Tempo total de atendimento: %d minutos\n", somaTempo);
    printf("Tempo medio de atendimento: %.2f minutos\n\n", media);

    if (media > 8.0) {
        printf("ALERTA: A media de atendimento ultrapassou 8 minutos (%.2f min).\n", media);
        printf("RECOMENDACAO: E necessario abrir um novo caixa de atendimento urgentemente!\n");
    } else {
        printf("SUCESSO: A media de atendimento esta dentro do limite ideal (%.2f min).\n", media);
        printf("RECOMENDACAO: Nao ha necessidade de abrir um novo caixa no momento.\n");
    }

    return 0;
}