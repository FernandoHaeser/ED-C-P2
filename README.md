# Agenda de contatos

## 1. Como compilar e executar

Requisitos: GCC ou Clang com C11, em Linux ou macOS. A função `strcasecmp`
é POSIX e não faz parte do C padrão. Make é opcional para automatizar
a compilação.

Na raiz do repositório:

```sh
make
./agenda
```

Sem Make:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic src/main.c src/contato.c src/lista.c src/menu.c src/validacoes.c -o agenda
./agenda
```

Para remover os executáveis gerados:

```sh
make clean
```

## 2. O que está pronto e o que falta

| Implementado para o checkpoint | Pendente para a entrega final |
| --- | --- |
| Organização em múltiplos arquivos | Remoção de contatos |
| Structs de contato, nodo e header | Busca exata com múltiplos resultados |
| Inicialização da lista | Testes das operações restantes |
| Cadastro e inserção ordenada | Revisão das demais validações de entrada |
| Validação de e-mail, telefone e CPF | |
| Listagem, tamanho e estado vazio | Relatório final em PDF |
| Liberação de memória | Revisão da documentação final |

As opções de busca e remoção aparecem no menu, mas mostram
`Funcionalidade em desenvolvimento.` Não executam essas operações ainda.

## 3. Organização dos arquivos

| Arquivo | Responsabilidade |
| --- | --- |
| [src/contato.h](src/contato.h) | Define `Contato` e declara as funções de leitura e exibição |
| [src/contato.c](src/contato.c) | Lê os campos e exibe um contato |
| [src/lista.h](src/lista.h) | Define `Nodo`, `Lista` e os contratos das operações |
| [src/lista.c](src/lista.c) | Inicializa, insere, lista, consulta o estado e libera a lista |
| [src/validacoes.h](src/validacoes.h) | Declara as validações de e-mail, telefone e CPF |
| [src/validacoes.c](src/validacoes.c) | Implementa as regras de formato e os dígitos verificadores do CPF |
| [src/menu.h](src/menu.h) | Declara as funções de interação com o usuário |
| [src/menu.c](src/menu.c) | Exibe o menu, lê a opção, limpa a tela e pausa entre telas |
| [src/main.c](src/main.c) | Controla o fluxo do programa |
| [Makefile](Makefile) | Automatiza compilação e limpeza |
| [.gitignore](.gitignore) | Evita versionar executáveis e arquivos de compilação |

Os arquivos `.h` são a interface dos módulos: apresentam os tipos e os
protótipos das funções. Os arquivos `.c` contêm o corpo dessas funções.
As diretivas `#ifndef`, `#define` e `#endif` evitam definições repetidas
quando o mesmo header é incluído mais de uma vez na mesma unidade de compilação.

**Atenção ao termo header:** um arquivo como `lista.h` é um arquivo de
cabeçalho; o header da lista é a estrutura `Lista` em memória. São conceitos
diferentes, apesar de usarem a mesma palavra.

## 4. As três estruturas

### `Contato`: os dados de uma pessoa

```c
typedef struct contato
{
    char nome[100];
    char email[80];
    char telefone[20];
    char cpf[15];
} Contato;
```

`struct` agrupa os quatro campos. `typedef` permite usar o nome `Contato`
em vez de escrever `struct contato` em todas as declarações.

Nome e sobrenome ficam juntos no campo `nome`. Telefone e CPF são strings
para preservar zeros iniciais e permitir pontuação. Cada string termina
em `\0`, portanto as capacidades úteis são 99, 79, 19 e 14 bytes.
Em UTF-8, alguns caracteres ocupam mais de um byte.

### `Nodo`: contato e ligações

```c
typedef struct nodo
{
    Contato dados;
    struct nodo *ant;
    struct nodo *prox;
} Nodo;
```

Cada nodo guarda um contato inteiro e dois endereços de memória:

- `ant`: endereço do nodo anterior.
- `prox`: endereço do próximo nodo.

É **duplamente encadeada** porque os nodos possuem ligações nos dois
sentidos. Os contatos não precisam ocupar posições consecutivas na
memória: os ponteiros conectam os nodos. `struct nodo *` referencia outro
nodo pelo endereço, sem colocar uma estrutura inteira dentro de outra.

### `Lista`: o header

```c
typedef struct lista
{
    Nodo *primeiro;
    Nodo *ultimo;
    int tamanho;
} Lista;
```

O header controla a lista inteira e **não armazena contato**:

- `primeiro`: endereço do primeiro nodo.
- `ultimo`: endereço do último nodo.
- `tamanho`: quantidade de contatos cadastrados.

Seguimos a representação sugerida pelo enunciado. Não há um nodo sentinela
adicional: o header é a própria `Lista`. Em `main`, ele é declarado como
variável local, `Lista lista`; os nodos são alocados dinamicamente.

```text
Lista vazia:
  primeiro = NULL
  ultimo   = NULL
  tamanho  = 0

Lista com três contatos:
  primeiro --> [Ana] <--> [Bruno] <--> [Carlos] <-- ultimo
  tamanho = 3

  Ana.ant = NULL
  Ana.prox = Bruno
  Bruno.ant = Ana
  Bruno.prox = Carlos
  Carlos.ant = Bruno
  Carlos.prox = NULL
```

`NULL` representa ausência de um nodo naquela direção. A lista não é circular.

## 5. Ponteiros e símbolos usados

| Expressão | Significado no programa |
| --- | --- |
| `Lista *lista` | Parâmetro que recebe o endereço de um header |
| `&lista` | Obtém o endereço da variável local para passá-lo a uma função |
| `lista->primeiro` | Acessa o campo `primeiro` pelo ponteiro para o header |
| `novo->dados` | Acessa o contato contido no nodo apontado por `novo` |
| `*contato = novo` | Copia o contato local para o destino apontado pelo parâmetro |
| `const Lista *lista` | Impede modificar o header através desse parâmetro |

As operações que alteram a lista recebem seu endereço para modificar o
header original. Se recebessem apenas uma cópia do header, alterações
em `primeiro`, `ultimo` e `tamanho` não seriam refletidas na variável de `main`.

## 6. Leitura e exibição: `contato.c`

### `lerCampo`

É uma função auxiliar `static`, visível somente dentro de `contato.c`.
Recebe a mensagem do campo, o vetor de destino e sua capacidade.

1. `fputs` imprime a mensagem sem acrescentar quebra de linha.
2. `fflush(stdout)` garante que o prompt seja exibido antes da leitura.
3. `fgets` lê uma linha, aceita espaços e respeita o limite do vetor.
4. `strchr` verifica se a quebra de linha foi lida. Se não foi, `getchar`
   consome o restante até a quebra de linha ou EOF.
5. `strcspn` encontra a primeira ocorrência de `\r` ou `\n`, que é
   substituída por `\0` para retirar a quebra de linha.
6. Retorna `FIELD_READ` quando leu o campo, `FIELD_INPUT_END` quando a
   leitura falhou e `FIELD_TOO_LONG` quando a linha não cabia no vetor.

O descarte do excedente impede que uma linha longa vire a resposta ao
próximo campo. Os caracteres descartados são contados: se algum foi
jogado fora, o campo é marcado como longo demais. Sem isso, um CPF
digitado com dígitos a mais seria cortado e poderia parecer válido.

### `readValidatedField`

Repete `lerCampo` até o valor passar no validador recebido. O validador
é um ponteiro para função (`FieldValidator`), então a mesma repetição
serve para e-mail, telefone e CPF. Campo inválido ou longo demais mostra
a mensagem de erro e pergunta de novo; fim da entrada retorna 0 e cancela
o cadastro.

### `lerContato`

Cria `Contato novo = {0}`, inicialmente com seus campos zerados, chama
`lerCampo` para o nome e `readValidatedField` para e-mail, telefone e CPF. `sizeof novo.nome`, por
exemplo, fornece a capacidade do vetor de nome.

O operador `!` testa se a leitura falhou. Com `||`, a expressão para de
avaliar os outros campos na primeira falha. Se todos forem lidos,
`*contato = novo` copia a estrutura inteira para o destino do chamador.
Isso evita inserir um cadastro parcial quando a entrada termina.

O retorno 1/0 foi escolhido para que `main` possa identificar sucesso e
interrupção do cadastro.

### `exibirContato`

Recebe uma cópia de `Contato` e usa `printf` com `%s` para imprimir os
quatro campos. Não altera os dados nem os ponteiros da lista.

## 7. Inicialização e consultas: `lista.c`

### `inicializarLista`

Define `primeiro` e `ultimo` como `NULL` e `tamanho` como zero. Prepara
uma lista nova para uso. Não aloca nenhum nodo.

Não deve ser usada sozinha para apagar uma lista preenchida: isso perderia
os endereços dos nodos antes de liberá-los. Para esvaziar, usamos `liberarLista`.

### `listaVazia`

Retorna o resultado de `lista->primeiro == NULL`: 1 quando vazia e 0
caso contrário. Não precisa percorrer a lista.

### `tamanhoLista`

Retorna o contador `lista->tamanho`. Cada inserção aumenta esse contador,
portanto não é necessário contar os nodos novamente a cada consulta.

## 8. Inserção ordenada: a operação principal

### Etapa 1: alocar o nodo

```c
Nodo *novo = malloc(sizeof *novo);
if (novo == NULL)
{
    return 0;
}
novo->dados = contato;
```

`malloc` solicita memória suficiente para um `Nodo` e devolve seu endereço.
`sizeof *novo` é o tamanho do tipo apontado, equivalente a `sizeof(Nodo)`
neste caso; ele não lê o conteúdo do nodo nessa expressão.

Se a alocação falhar, o retorno é `NULL` e a função termina sem alterar
a lista. Em caso de sucesso, copiamos o contato para o nodo. Os ponteiros
`ant` e `prox` são preenchidos nas etapas seguintes, pois `malloc` não
inicializa o conteúdo da memória.

### Etapa 2: encontrar a posição

```c
Nodo *atual = lista->primeiro;
while (atual != NULL && strcasecmp(atual->dados.nome, contato.nome) <= 0)
{
    atual = atual->prox;
}
```

Começamos no primeiro nodo e avançamos enquanto seu nome vem antes ou
é equivalente ao novo. Ao terminar, `atual` aponta para o primeiro nome
maior que o novo, ou vale `NULL` se chegamos ao final.

`&&` avalia a comparação dos nomes somente se `atual != NULL` for
verdadeiro, evitando acessar os dados de um endereço nulo.

`strcasecmp` compara os nomes completos ignorando maiúsculas e minúsculas:

| Retorno | Interpretação |
| --- | --- |
| Menor que zero | O primeiro nome vem antes do segundo |
| Zero | Os nomes são equivalentes para a comparação |
| Maior que zero | O primeiro nome vem depois do segundo |

O teste `<= 0` avança também pelos equivalentes. Assim, contatos com nomes
equivalentes preservam a ordem de cadastro. Não há bloqueio de duplicados.
A comparação não garante ordenação linguística portuguesa para acentos.

### Etapa 3: conectar nos quatro casos

**Lista vazia:** `atual` e `ultimo` são `NULL`. O novo nodo recebe `ant`
e `prox` nulos, e os dois extremos do header passam a apontar para ele.

```text
Antes:  primeiro = NULL, ultimo = NULL
Depois: primeiro --> [Carlos] <-- ultimo
                     ant = NULL, prox = NULL
```

**Inserção no final:** `atual == NULL`, mas já existe um último nodo.
`novo->ant` recebe o antigo último; `novo->prox` fica `NULL`; o antigo
último passa a apontar para o novo; `lista->ultimo` é atualizado.

```text
Antes:  Ana <--> Bruno
Depois: Ana <--> Bruno <--> Carlos
```

**Inserção no início:** `atual` aponta para o primeiro nodo e seu `ant`
é `NULL`. O novo recebe `ant = NULL` e `prox = atual`. O header atualiza
`primeiro`, e o antigo primeiro passa a ter o novo como anterior.

```text
Antes:  Bruno <--> Carlos
Depois: Ana <--> Bruno <--> Carlos
```

**Inserção no meio:** `atual` possui um anterior. O novo aponta para os
dois vizinhos, e os vizinhos passam a apontar para o novo:

```c
novo->ant = atual->ant;
novo->prox = atual;
```

O código executa `atual->ant->prox = novo` e depois `atual->ant = novo`.
Precisamos usar o endereço do antigo anterior antes de substituir essa
referência; caso contrário, perderíamos a ligação necessária.

```text
Antes:  Ana <----------> Carlos
Depois: Ana <--> Bruno <--> Carlos
```

O código reúne vazia/final no ramo `atual == NULL` e início/meio no outro
ramo. São dois ramos principais cobrindo as quatro situações.

### Etapa 4: atualizar o contador

Depois de conectar o nodo, `lista->tamanho++` aumenta o total e `return 1`
informa sucesso. Não há uma função de ordenação posterior: a lista já
fica ordenada ao concluir cada inserção.

## 9. Listagem e liberação de memória

### `listarContatos`

Se a lista estiver vazia, imprime uma mensagem e retorna. Caso contrário,
percorre os nodos de `primeiro` até `NULL`, seguindo `prox` e chamando
`exibirContato(atual->dados)` para cada um.

A listagem usa só o sentido de ida, mas o sentido de volta também está
mantido pelos ponteiros `ant`.

### `liberarLista`

```c
Nodo *atual = lista->primeiro;
while (atual != NULL)
{
    Nodo *proximo = atual->prox;
    free(atual);
    atual = proximo;
}
inicializarLista(lista);
```

**`malloc` aloca; `free` libera.** A memória de um nodo continua reservada
até ser liberada, mesmo depois de a função de inserção terminar.

Antes de liberar um nodo, salvamos o endereço do próximo. Depois de
`free(atual)`, não podemos acessar `atual->prox`, pois o nodo já foi
liberado. Usamos então `proximo` para continuar o percurso.

Ao terminar, reinicializamos o header. A lista volta a ter extremos
nulos e tamanho zero, podendo ser reutilizada. Liberar uma lista já
vazia também é seguro.

Não usamos `free` no header: ele é uma variável local de `main`, não foi
criado por `malloc`. Também não liberamos nome, e-mail, telefone ou CPF
separadamente: esses vetores pertencem ao contato dentro do próprio nodo.

## 10. Validações: `validacoes.c`

As funções retornam 1 quando o valor é válido e 0 caso contrário. São
puras: só olham o texto recebido, sem ler a entrada nem imprimir nada,
o que permite testá-las isoladamente.

### `isValidEmail`

Exige exatamente um `@`, com algo antes dele, e nenhum espaço ou caractere
não imprimível. O domínio precisa ter ao menos um ponto, sem começar ou
terminar com ponto e sem `..`. Exemplo válido: `ana@mail.ufsc.br`.

### `isValidPhone`

Aceita dígitos, espaço, parênteses e hífen. Conta os dígitos: precisam
ser 10 (fixo) ou 11 (celular), ou seja, DDD + número, e o DDD não começa
com 0. Exemplos válidos: `(48) 99999-9999`, `4833334444`.

### `isValidCpf`

Aceita dígitos, ponto e hífen, e exige 11 dígitos que não sejam todos
iguais (`111.111.111-11` passa na conta, mas não é um CPF real). Depois
confere os dois dígitos verificadores:

1. Multiplica os 9 primeiros dígitos pelos pesos 10, 9, ..., 2 e soma.
2. Calcula `(soma * 10) % 11`; resultado 10 vira 0. Esse é o 10º dígito.
3. Repete com os 10 primeiros dígitos e pesos 11, 10, ..., 2 para o 11º.

Exemplo válido: `529.982.247-25`.

`extractDigits`, auxiliar `static`, separa os dígitos e recusa qualquer
caractere fora dos separadores permitidos. Também recusa mais dígitos
do que o vetor comporta, evitando escrita fora dos limites.

## 11. Menu e fluxo: `menu.c` e `main.c`

A interação com o usuário fica em `menu.c`, separada do fluxo em `main.c`.
Assim, `main` decide **o que** fazer e `menu.c` cuida de **como** conversar
com o terminal.

### `showMenu`

Imprime as opções. `puts` é usado para textos fixos, acrescentando uma
quebra de linha automaticamente. Por exemplo, `puts("Texto");` produz
a mesma saída que `printf("Texto\n");`.

Quando há um valor a incluir, usamos `printf`, como em
`printf("Total de contatos: %d\n", tamanhoLista(&lista));`.

### `readMenuOption`

Lê a linha em `char line[32]`, descarta o excedente e retira a quebra
de linha. Aceita exatamente um caractere entre `'0'` e `'6'`.

- `line[0] - '0'` converte o caractere numérico em inteiro.
- `MENU_INVALID_OPTION` (-2) significa opção inválida.
- `MENU_INPUT_END` (-1) significa fim da entrada ou erro de leitura.

`strlen` verifica o comprimento. Uma entrada como `12`, `abc` ou ` 1 `
é inválida nesta interface. A leitura por linha evita deixar letras
pendentes na entrada, o que poderia repetir uma falha indefinidamente.

### `clearScreen` e `waitForEnter`

`clearScreen` envia a sequência ANSI `\033[H\033[2J`, que move o cursor
para o topo e apaga a tela. Não usamos `system("clear")` porque isso abre
um shell só para limpar a tela.

`waitForEnter` mostra `Aperte ENTER para continuar...` e lê até a quebra
de linha, para que o resultado de uma operação não suma na próxima limpeza.
Retorna 0 se a entrada acabar (EOF), e `main` encerra o programa.

As duas funções só agem quando entrada e saída são um terminal
(`isatty`). Com entrada vinda de arquivo ou pipe, elas não fazem nada:
a pausa consumiria a próxima resposta do roteiro e a sequência ANSI
apareceria como lixo na saída gravada.

### `showInvalidOptionCat`

Desenha um gato em ASCII art junto da mensagem `Opcao invalida.`.

### `main`

1. Cria `Lista lista` e chama `inicializarLista(&lista)`.
2. Define `executando = 1` e o resultado inicial como `EXIT_SUCCESS`.
3. Enquanto estiver executando, limpa a tela, exibe o menu, lê a opção,
   limpa a tela de novo e usa `switch` para escolher a ação. Depois da
   ação, espera o ENTER antes de voltar ao menu.
4. Na opção 1, lê o contato e chama `inserirContato`. Se a entrada acaba,
   cancela o cadastro. Se faltar memória, informa o erro em `stderr`,
   define `EXIT_FAILURE` e encerra o laço.
5. Nas opções 2 e 3, informa que a funcionalidade está em desenvolvimento.
6. Na opção 4, chama a listagem; na 5, mostra o tamanho; na 6, consulta
   se está vazia. O operador `condicao ? texto1 : texto2` seleciona a mensagem.
7. Na opção 0 ou no fim da entrada, define `executando = 0`. Entradas
   inválidas mostram uma mensagem e permitem tentar novamente.
8. Depois do laço, chama `liberarLista`, imprime a mensagem de encerramento
   e retorna o resultado ao sistema operacional.

Os blocos do `switch` usam `break` para não executar a opção seguinte.
Na opção de cadastro, as chaves delimitam o escopo da variável `Contato`.
Todos os caminhos de encerramento controlados por `main` passam pela
liberação da lista.

## 12. Bibliotecas e recursos utilizados

| Biblioteca/recurso | Uso |
| --- | --- |
| `<stdio.h>` | Entrada, saída, `EOF`, `stdin`, `stdout` e `stderr` |
| `<stdlib.h>` | `malloc`, `free`, `EXIT_SUCCESS` e `EXIT_FAILURE` |
| `<string.h>` | `strchr`, `strcspn`, `strlen` e `strstr` |
| `<ctype.h>` | `isdigit` e `isgraph`, classificação de caracteres |
| `<strings.h>` | `strcasecmp`, função POSIX |
| `<unistd.h>` | `isatty`, `STDIN_FILENO` e `STDOUT_FILENO`, recursos POSIX |
| `static` em funções | Restringe a função ao próprio arquivo `.c` |
| `const` | Restringe alterações através do parâmetro ou ponteiro declarado |

## 13. Regras que a lista precisa manter

- Se estiver vazia, `primeiro == NULL`, `ultimo == NULL` e `tamanho == 0`.
- Se estiver preenchida, `primeiro->ant == NULL` e `ultimo->prox == NULL`.
- Se um nodo aponta para o próximo, esse próximo aponta de volta para ele.
- A quantidade de nodos corresponde ao contador do header.
- Os nomes permanecem em ordem crescente, ignorando caixa.

| Operação | Custo de tempo |
| --- | --- |
| Inicializar, consultar tamanho ou verificar estado vazio | O(1) |
| Inserir | O(n) no pior caso, pelo percurso até a posição |
| Conectar o nodo após encontrar a posição | O(1) |
| Listar ou liberar | O(n) |

`n` é a quantidade de nodos; essas estimativas consideram os campos de
texto com os limites fixos do programa. O armazenamento total é O(n).

## 14. Compilação e verificações informais

O `Makefile` compila os arquivos com `-std=c11`, `-Wall`, `-Wextra`,
`-Wpedantic` e `-Werror`. São opções para selecionar a versão de C e
tratar avisos como erros. `-Isrc` define onde procurar os headers.
Os alvos `all` e `clean` compilam e removem o executável, respectivamente.

Os arquivos de testes automatizados não fazem parte desta entrega.
Para verificar o checkpoint manualmente, siga o roteiro abaixo. Os testes
de busca, remoção e dos demais cenários ficam para a entrega final.

## 15. Roteiro para apresentar amanhã

### Abertura sugerida

> Nosso programa gerencia contatos em uma lista duplamente encadeada com
> header. Cada nodo guarda um contato e os ponteiros para o anterior e o
> próximo. O header guarda o primeiro, o último e o tamanho. Já implementamos
> cadastro, inserção ordenada, listagem, consultas e liberação de memória.

### Demonstração no terminal

1. Execute `./agenda` e use 6 e 5 para mostrar lista vazia e tamanho zero.
2. Cadastre pela opção 1 os cinco contatos abaixo, preenchendo os demais campos.
3. Use 4 para listar e 5 para mostrar o tamanho 5.
4. Cadastre `Zilda Reis` para demonstrar uma inserção no final e liste novamente.
5. Mostre que 2 e 3 estão pendentes e use 0 para encerrar.

| Ordem de cadastro | Nome | Posição demonstrada |
| --- | --- | --- |
| 1 | Carlos Silva | Lista vazia |
| 2 | Ana Souza | Início |
| 3 | Bruno Lima | Meio |
| 4 | Ana Silva | Novo início |
| 5 | ana silva | Após o nome equivalente |

Após os cinco primeiros cadastros, a listagem será:

```text
Ana Silva
ana silva
Ana Souza
Bruno Lima
Carlos Silva
```

### Código para abrir durante a explicação

1. Em `lista.h`, mostre as estruturas `Nodo` e `Lista`.
2. Em `lista.c`, mostre a inicialização, o `malloc`, o percurso com
   `strcasecmp` e os ramos que atualizam os ponteiros.
3. Mostre `liberarLista`, destacando por que salvamos `proximo` antes de `free`.
4. Em `main.c`, mostre onde a lista é inicializada e liberada.

### Perguntas que podem aparecer

| Pergunta | Resposta para estudar |
| --- | --- |
| Por que a lista é dinâmica? | Alocamos um nodo a cada cadastro, sem reservar um vetor de contatos com quantidade fixa |
| O header guarda contato? | Não; guarda os extremos e o contador |
| Por que há dois ponteiros no nodo? | Para permitir acesso ao anterior e ao próximo |
| Como a ordenação é mantida? | Percorremos até a posição correta e ligamos o novo nodo ali |
| Existe ordenação posterior? | Não; cada inserção já mantém a ordem |
| Como tratamos nomes iguais? | São aceitos e inseridos depois dos equivalentes anteriores |
| `malloc` libera memória? | Não; aloca. Quem libera é `free` |
| Por que guardar `proximo` antes de liberar? | Porque não podemos acessar os campos de um nodo após `free` |
| Por que não liberar o header com `free`? | Ele é uma variável local, não uma alocação feita com `malloc` |
| Por que manter `tamanho` no header? | Para consultar a quantidade sem percorrer a lista |

Como pontos de atenção técnicos, expliquem a atualização dos dois sentidos
dos ponteiros, o tratamento dos extremos e a liberação sem acessar memória
já liberada. Relatem como dificuldades do grupo apenas as que vocês
realmente encontraram ao estudar e executar o programa.

## 16. Limitações e próxima etapa

A agenda existe apenas em memória: os dados não persistem após o programa
encerrar. O nome aceita campo vazio e é truncado se for longo demais.
E-mail, telefone e CPF são validados só quanto ao formato: não há como
saber se o e-mail existe ou se o CPF pertence à pessoa. As funções da lista pressupõem
que o chamador fornece um header válido e inicializado.

`removerContato` e `buscarContato` possuem somente protótipos em `lista.h`.
Como não são chamadas nesta versão, isso não impede a compilação.

Para concluir o trabalho, a remoção deverá atualizar os vizinhos, os
extremos e o contador, e liberar o nodo removido. A busca deverá comparar
o nome completo sem diferenciar caixa e exibir todos os resultados
equivalentes. Também faltam os testes dessas operações e o PDF final.

## 17. Uso de IA

A implementação, os testes e a documentação foram elaborados com auxílio
do Codex. O grupo deve revisar o código, executar os cenários e compreender
as decisões para a apresentação. No relatório final, deverá registrar o
uso de IA e como as respostas foram avaliadas, conforme o enunciado.
