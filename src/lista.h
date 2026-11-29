#ifndef LISTA_H
#define LISTA_H

#include "contato.h"

typedef struct nodo
{
    Contato dados;
    struct nodo *ant;
    struct nodo *prox;
} Nodo;

typedef struct lista
{
    Nodo *primeiro;
    Nodo *ultimo;
    int tamanho;
} Lista;

void inicializarLista(Lista *lista);
int listaVazia(const Lista *lista);
int tamanhoLista(const Lista *lista);
int inserirContato(Lista *lista, Contato contato);
void listarContatos(const Lista *lista);
void liberarLista(Lista *lista);

void removerContato(Lista *lista, const char *nome);
void buscarContato(const Lista *lista, const char *nome);

#endif
