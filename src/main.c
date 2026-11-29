#include <stdio.h>
#include <stdlib.h>

#include "contato.h"
#include "lista.h"
#include "menu.h"

int main(void)
{
    Lista lista;
    int executando = 1;
    int resultado = EXIT_SUCCESS;
    inicializarLista(&lista);

    while (executando)
    {
        clearScreen();
        showMenu();
        int opcao = readMenuOption();
        putchar('\n');
        if (opcao != 0 && opcao != MENU_INPUT_END)
        {
            clearScreen();
        }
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
        case MENU_INPUT_END:
            executando = 0;
            break;
        default:
            puts("Opcao invalida.");
            showInvalidOptionCat();
            break;
        }
        if (executando && !waitForEnter())
        {
            executando = 0;
        }
    }

    liberarLista(&lista);
    puts("Programa encerrado. Memoria da lista liberada.");
    return resultado;
}
