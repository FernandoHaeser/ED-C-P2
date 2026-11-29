#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

#include "lista.h"

void inicializarLista(Lista *lista)
{
    lista->primeiro = NULL;
    lista->ultimo = NULL;
    lista->tamanho = 0;
}

int listaVazia(const Lista *lista)
{
    return lista->primeiro == NULL;
}

int tamanhoLista(const Lista *lista)
{
    return lista->tamanho;
}

int inserirContato(Lista *lista, Contato contato)
{
    Nodo *novo = malloc(sizeof *novo);
    if (novo == NULL)
    {
        return 0;
    }
    novo->dados = contato;

    Nodo *atual = lista->primeiro;
    while (atual != NULL && strcasecmp(atual->dados.nome, contato.nome) <= 0)
    {
        atual = atual->prox;
    }

    if (atual == NULL)
    {
        novo->ant = lista->ultimo;
        novo->prox = NULL;
        if (lista->ultimo != NULL)
        {
            lista->ultimo->prox = novo;
        }
        else
        {
            lista->primeiro = novo;
        }
        lista->ultimo = novo;
    }
    else
    {
        novo->ant = atual->ant;
        novo->prox = atual;
        if (atual->ant != NULL)
        {
            atual->ant->prox = novo;
        }
        else
        {
            lista->primeiro = novo;
        }
        atual->ant = novo;
    }
    lista->tamanho++;
    return 1;
}

void listarContatos(const Lista *lista)
{
    if (listaVazia(lista))
    {
        puts("A lista esta vazia.");
        return;
    }
    for (const Nodo *atual = lista->primeiro; atual != NULL; atual = atual->prox)
    {
        exibirContato(atual->dados);
        puts("--------------------------------");
    }
}

void liberarLista(Lista *lista)
{
    Nodo *atual = lista->primeiro;
    while (atual != NULL)
    {
        Nodo *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    inicializarLista(lista);
}
