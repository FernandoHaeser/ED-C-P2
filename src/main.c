#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "contato.h"
#include "lista.h"

static void exibirMenu(void)
{
    puts("\n================================");
    puts("       AGENDA DE CONTATOS");
    puts("================================");
    puts("1 - Inserir contato");
    puts("2 - Remover contato");
    puts("3 - Buscar contato");
    puts("4 - Listar contatos");
    puts("5 - Exibir tamanho da lista");
    puts("6 - Verificar se a lista esta vazia");
    puts("0 - Sair");
    fputs("Escolha uma opcao: ", stdout);
    fflush(stdout);
}

static int lerOpcao(void)
{
    char linha[32];
    if (fgets(linha, sizeof linha, stdin) == NULL)
    {
        return -1;
    }
    if (strchr(linha, '\n') == NULL)
    {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF)
        {
        }
    }
    linha[strcspn(linha, "\r\n")] = '\0';
    if (strlen(linha) != 1 || linha[0] < '0' || linha[0] > '6')
    {
        return -2;
    }
    return linha[0] - '0';
}

int main(void)
{
    Lista lista;
    int executando = 1;
    int resultado = EXIT_SUCCESS;
    inicializarLista(&lista);

    while (executando)
    {
        exibirMenu();
        int opcao = lerOpcao();
        putchar('\n');
        switch (opcao)
        {
        case 1:
        {
            Contato contato;
            if (!lerContato(&contato))
            {
                puts("\nEntrada encerrada. Cadastro cancelado.");
                executando = 0;
            }
            else if (!inserirContato(&lista, contato))
            {
                fputs("\nNao foi possivel alocar memoria para o contato.\n", stderr);
                resultado = EXIT_FAILURE;
                executando = 0;
            }
            else
            {
                puts("\nContato inserido com sucesso.");
            }
            break;
        }
        case 2:
        case 3:
            puts("Funcionalidade em desenvolvimento.");
            break;
        case 4:
            listarContatos(&lista);
            break;
        case 5:
            printf("Total de contatos: %d\n", tamanhoLista(&lista));
            break;
        case 6:
            puts(listaVazia(&lista) ? "A lista esta vazia." : "A lista nao esta vazia.");
            break;
        case 0:
        case -1:
            executando = 0;
            break;
        default:
            puts("Opcao invalida.");
            break;
        }
    }

    liberarLista(&lista);
    puts("Programa encerrado. Memoria da lista liberada.");
    return resultado;
}
