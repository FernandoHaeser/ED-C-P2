#ifndef CONTATO_H
#define CONTATO_H

typedef struct contato
{
    char nome[100];
    char email[80];
    char telefone[20];
    char cpf[15];
} Contato;

int lerContato(Contato *contato);
void exibirContato(Contato contato);

#endif
