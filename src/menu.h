#ifndef MENU_H
#define MENU_H

#define MENU_INPUT_END -1
#define MENU_INVALID_OPTION -2

void clearScreen(void);
void showMenu(void);
int readMenuOption(void);
int waitForEnter(void);
void showInvalidOptionCat(void);

#endif
