#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "menu.h"

static int isInteractiveTerminal(void)
{
    return isatty(STDIN_FILENO) && isatty(STDOUT_FILENO);
}

static void discardRestOfLine(void)
{
    int character;
    while ((character = getchar()) != '\n' && character != EOF)
    {
    }
}

void clearScreen(void)
{
    if (!isInteractiveTerminal())
    {
        return;
    }
    fputs("\033[H\033[2J", stdout);
    fflush(stdout);
}

void showMenu(void)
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

int readMenuOption(void)
{
    char line[32];
    if (fgets(line, sizeof line, stdin) == NULL)
    {
        return MENU_INPUT_END;
    }
    if (strchr(line, '\n') == NULL)
    {
        discardRestOfLine();
    }
    line[strcspn(line, "\r\n")] = '\0';
    if (strlen(line) != 1 || line[0] < '0' || line[0] > '6')
    {
        return MENU_INVALID_OPTION;
    }
    return line[0] - '0';
}

int waitForEnter(void)
{
    if (!isInteractiveTerminal())
    {
        return 1;
    }
    fputs("\nAperte ENTER para continuar...", stdout);
    fflush(stdout);
    int character;
    while ((character = getchar()) != '\n')
    {
        if (character == EOF)
        {
            return 0;
        }
    }
    return 1;
}

void showInvalidOptionCat(void)
{
    puts("");
    puts("──────▄▀▄─────▄▀▄");
    puts("─────▄█░░▀▀▀▀▀░░█▄");
    puts("─▄▄──█░░░░░░░░░░░█──▄▄");
    puts("█▄▄█─█░░▀░░┬░░▀░░█─█▄▄█");
}
