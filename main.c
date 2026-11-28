#include <stdio.h>
#include <string.h>
#include "lexer.h"

int main(int argc, char *argv[]) {
if (argc != 2)
{
    printf("Usage: ./lexer <filename.c>\n");
    return 1;
}

if (strcmp(argv[1] + strlen(argv[1]) - 2, ".c") != 0)
{
    printf("Error: Please provide a .c file\n");
    return 1;
}

    if (initializeLexer(argv[1]) == 0)
{
    return 1;
}

    Token token;
    while ((token = getNextToken()).type != END_OF_FILE) {
        printf("Token: %s, Type: %d\n", token.lexeme, token.type);
    }

    return 0;
}

