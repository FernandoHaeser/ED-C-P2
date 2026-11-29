#include <stdio.h>
#include <string.h>

#include "contato.h"

static int lerCampo(const char *mensagem, char *destino, int capacidade)
{
    fputs(mensagem, stdout);
    fflush(stdout);
    if (fgets(destino, capacidade, stdin) == NULL)
    {
        return 0;
    }
    if (strchr(destino, '\n') == NULL)
    {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF)
        {
        }
    }
    destino[strcspn(destino, "\r\n")] = '\0';
    return 1;
}

int lerContato(Contato *contato)
{
    Contato novo = {0};
    if (!lerCampo("Nome completo: ", novo.nome, sizeof novo.nome) ||
        !lerCampo("E-mail: ", novo.email, sizeof novo.email) ||
        !lerCampo("Telefone: ", novo.telefone, sizeof novo.telefone) ||
        !lerCampo("CPF: ", novo.cpf, sizeof novo.cpf))
    {
        return 0;
    }
    *contato = novo;
    return 1;
}

void exibirContato(Contato contato)
{
    printf("Nome: %s\n", contato.nome);
    printf("E-mail: %s\n", contato.email);
    printf("Telefone: %s\n", contato.telefone);
    printf("CPF: %s\n", contato.cpf);
}
