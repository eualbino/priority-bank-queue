#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"queue.h"

#define MAX_CLIENTES 100
#define MAX_ATENDIDOS 1000
#define TAM_NOME 100
#define MAX_PRIORIDADES_SEGUIDAS 3

typedef struct {
    t_queue *geral;
    t_queue *prioridade;
    t_queue *atendidos;
    int prioridades_seguidas;
} t_banco;

void free_names(t_queue *fila) {
    char *nome;
    while (out(fila, &nome)) {
        free(nome);
    }
}

void destroy_bank(t_banco *banco) {
    if (banco->geral != NULL) {
        free_names(banco->geral);
        destroy(banco->geral);
    }
    if (banco->prioridade != NULL) {
        free_names(banco->prioridade);
        destroy(banco->prioridade);
    }
    if (banco->atendidos != NULL) {
        free_names(banco->atendidos);
        destroy(banco->atendidos);
    }
}

int create_bank(t_banco *banco) {
    banco->geral = create_queue(MAX_CLIENTES);
    banco->prioridade = create_queue(MAX_CLIENTES);
    banco->atendidos = create_queue(MAX_ATENDIDOS);
    banco->prioridades_seguidas = 0;

    if (banco->geral == NULL || banco->prioridade == NULL || banco->atendidos == NULL) {
        destroy_bank(banco);
        return 0;
    }
    return 1;
}

char* copy_name(const char *nome) {
    char *copia = malloc(strlen(nome) + 1);
    if (copia != NULL) {
        strcpy(copia, nome);
    }
    return copia;
}

int add_client(t_queue *fila) {
    char nome[TAM_NOME];
    if (scanf(" %99[^\n]", nome) != 1) {
        return 0;
    }

    char *copia = copy_name(nome);
    if (copia == NULL || !in(fila, copia)) {
        free(copia);
        return 0;
    }
    return 1;
}

int can_call_priority(t_banco *banco) {
    if (is_empty(banco->prioridade)) {
        return 0;
    }
    return banco->prioridades_seguidas < MAX_PRIORIDADES_SEGUIDAS || is_empty(banco->geral);
}

int call_next(t_banco *banco) {
    char *nome;

    if (can_call_priority(banco)) {
        out(banco->prioridade, &nome);
        banco->prioridades_seguidas++;
    } else if (out(banco->geral, &nome)) {
        banco->prioridades_seguidas = 0;
    } else {
        return 0;
    }

    if (!in(banco->atendidos, nome)) {
        free(nome);
        return 0;
    }
    return 1;
}

void print_served(t_queue *atendidos) {
    char *nome;
    while (out(atendidos, &nome)) {
        printf("%s\n", nome);
        free(nome);
    }
}

int main(int argc, char const *argv[]) {
    t_banco banco;
    if (!create_bank(&banco)) {
        printf("Erro ao criar as filas\n");
        return 1;
    }

    char comando;
    while (scanf(" %c", &comando) == 1 && comando != 'f') {
        if (comando == 'g') {
            add_client(banco.geral);
        } else if (comando == 'p') {
            add_client(banco.prioridade);
        } else if (comando == 's') {
            call_next(&banco);
        }
    }

    print_served(banco.atendidos);
    destroy_bank(&banco);
    return 0;
}
