#include <stdio.h>
#include <string.h>

#include "contato.h"
#include "validacoes.h"

typedef enum
{
    FIELD_INPUT_END,
    FIELD_READ,
    FIELD_TOO_LONG
} FieldReadResult;

typedef int (*FieldValidator)(const char *value);

static FieldReadResult lerCampo(const char *mensagem, char *destino, int capacidade)
{
    fputs(mensagem, stdout);
    fflush(stdout);
    if (fgets(destino, capacidade, stdin) == NULL)
    {
        return FIELD_INPUT_END;
    }
    int discardedCharacters = 0;
    if (strchr(destino, '\n') == NULL)
    {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF)
        {
            if (caractere != '\r')
            {
                discardedCharacters++;
            }
        }
    }
    destino[strcspn(destino, "\r\n")] = '\0';
    return discardedCharacters > 0 ? FIELD_TOO_LONG : FIELD_READ;
}

static int readValidatedField(const char *mensagem, char *destino, int capacidade,
                              FieldValidator validator, const char *invalidMessage)
{
    while (1)
    {
        FieldReadResult result = lerCampo(mensagem, destino, capacidade);
        if (result == FIELD_INPUT_END)
        {
            return 0;
        }
        if (result == FIELD_READ && validator(destino))
        {
            return 1;
        }
        puts(invalidMessage);
    }
}

int lerContato(Contato *contato)
{
    Contato novo = {0};
    if (lerCampo("Nome completo: ", novo.nome, sizeof novo.nome) == FIELD_INPUT_END ||
        !readValidatedField("E-mail: ", novo.email, sizeof novo.email, isValidEmail,
                            "E-mail invalido. Use o formato nome@dominio.com.") ||
        !readValidatedField("Telefone: ", novo.telefone, sizeof novo.telefone, isValidPhone,
                            "Telefone invalido. Informe DDD + numero, ex.: (48) 99999-9999.") ||
        !readValidatedField("CPF: ", novo.cpf, sizeof novo.cpf, isValidCpf,
                            "CPF invalido. Confira os 11 digitos, ex.: 529.982.247-25."))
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
