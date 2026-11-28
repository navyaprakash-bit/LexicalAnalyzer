#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

static const char* keywords[MAX_KEYWORDS] = {
	"int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
	"char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"
};

static const char* operators = "+-*/%=!<>|&";
static const char* specialCharacters = ",;{}()[]";

static FILE *fp;
static int braces_count = 0;
static int parentheses_count = 0;
static int sqb_count = 0;
static int line_has_statement = 0;
int initializeLexer(const char *filename)
{
	fp = fopen(filename, "r");

	if( fp == NULL)
	{
		perror("fopen");
		return 0;
	}
	return 1;
}

Token getNextToken()
{
	Token token;
	token.type = UNKNOWN;

	char ch;

	ch = fgetc(fp);

	if(ch == EOF)
	{
		if( braces_count > 0)
		{
			printf(" Error : Missing } brackets \n");
		}
		if(parentheses_count > 0)
		{
			printf("Error : Missing ) brackets \n");
		}
		if(sqb_count > 0)
		{
			printf(" Error : Missing ] brackets \n");
		}
		token.type = END_OF_FILE;
		return token;
	}
	while(ch != EOF && isspace(ch)&& ch != '\n')
	{
		ch = fgetc(fp);
	}
	if(ch == '\n') 
	{

/*		if(line_has_statement == 1)
{
    printf("Error : Missing ;\n");
    line_has_statement = 0;
}*/
		if( sqb_count > 0)
		{
			printf("Error : [ and ] should be on the same line\n");
			sqb_count = 0;
		}

		ch = fgetc(fp);
	}
	if(ch == EOF)
	{   if(braces_count > 0)
    {
        printf(" Error : Missing } brackets \n");
    }

    if(parentheses_count > 0)
    {
        printf("Error : Missing ) brackets \n");
    }

    if(sqb_count > 0)
    {
        printf(" Error : Missing ] brackets \n");
    }
		token.type = END_OF_FILE;
		return token;
	}

	if( ch == EOF)
	{ 
		if( braces_count > 0)
		{
			printf(" Error : Missing } brackets \n");
		}
		if(parentheses_count > 0)
		{
			printf(" Error : Missing ) bracket \n");
		}
		if(sqb_count > 0)
		{
			printf("Error : Missing ] bracket \n");
		}

		token.type = END_OF_FILE;
		return token;
	}
	if( ch == '"')
	{
		token.lexeme[0] =  ch;
		int i = 1;

		while((ch = fgetc(fp)) != '"' && ch != EOF)
		{
			token.lexeme[i] = ch;
			i++;
		}
		if (ch == '"')
		{
			token.lexeme[i] = ch;
			i++;
		}
		token.lexeme[i] = '\0';

		token.type = STRING_CONSTANT;
		line_has_statement = 1;
		return token;
	}
	if( ch == '\'')
	{
		token.lexeme[0] = ch;

		ch = fgetc(fp);
		token.lexeme[1] = ch;
		if(ch == '\\')
		{
			ch = fgetc(fp);
			token.lexeme[2] = ch;

			ch = fgetc(fp);
			token.lexeme[3] = ch;

			token.lexeme[4] = '\0';
		}
		else
		{
			ch = fgetc(fp);
			token.lexeme[2] = ch;

			token.lexeme[3] ='\0';
		}
		token.type = CHARACTER_CONSTANT;
		line_has_statement = 1;
		return token;
	}

	if( ch == '#')
	{
		token.lexeme[0] = ch;
		int i = 1;

		while((ch = fgetc(fp)) != '\n' && ch != EOF)
		{
			token.lexeme[i] = ch;
			i++;
		}
		token.lexeme[i] = '\0';

		token.type = PREPROCESSOR_DIRECTIVE;
		return token;
	}

	if(strchr(operators, ch))
	{
		token.lexeme[0] = ch;
		ch = fgetc(fp);

		if(ch == '/')
		{
			while((ch = fgetc(fp)) != '\n' && ch != EOF )
			{
			}
			return getNextToken();
		}

		if( ch == '*')
		{
			char prev = 0;

			while((ch = fgetc(fp)) != EOF)
			{
				if(prev == '*' && ch == '/')
				{
					break;
				}
				prev = ch;
			}
			if(ch == EOF)
			{
				printf("Error: Missing */\n");
				token.type = END_OF_FILE;
				return token;
			}
			return getNextToken();
		}


		if( strchr(operators, ch))
		{
			token.lexeme[1] = ch;
			token.lexeme[2] = '\0';
		}
		else
		{
			ungetc(ch, fp);
			token.lexeme[1] = '\0';
		}

		token.type = OPERATOR;	
		return token;

	}

	if (isSpecialCharacter(ch))
	{
		token.lexeme[0] = ch;
		token.lexeme[1] = '\0';
		token.type = SPECIAL_CHARACTER;

		if(ch == '{')
		{
			braces_count++;
		}
		else if( ch == '}')
		{
			if(line_has_statement == 1)
{
    printf("Error : Missing ;\n");
    line_has_statement = 0;
}
			if( braces_count == 0)
			{
				printf("Error : Extra } bracket \n");
				return token;
			}
			braces_count--;
		}
		else if( ch =='(')
		{
			parentheses_count++;
		}
		else if( ch == ')')
		{
			if( parentheses_count == 0)
			{
				printf("Error : Extra ) bracket \n");
				return token ;
			}
			parentheses_count--;
		}
		else if( ch == '[')
		{
			sqb_count++;
		}
		else if( ch == ']')
		{
			if(sqb_count == 0)
			{
				printf(" Error : Extra ] bracket \n");
				return token;
			}
			sqb_count--;
		}
		if(ch == ';')
{
    line_has_statement = 0;
}
		return token;
	}
	token.lexeme[0] = ch;
	int i = 1;

	while(ch != EOF && !isspace(ch) && !isSpecialCharacter(ch) && !strchr(operators,ch))
	{
		ch = fgetc(fp);
		if( ch != EOF && !isspace(ch) && !isSpecialCharacter(ch)&& !strchr(operators, ch))
		{
			token.lexeme[i] = ch;
			i++;
		}
	}
	if (isSpecialCharacter(ch) || strchr(operators, ch))
	{
		ungetc(ch, fp);
	}
	if(ch == '\n')
{
    ungetc(ch, fp);
}
	token.lexeme[i] = '\0';
	int constant;
	constant = isConstant(token.lexeme);
	if(isKeyword(token.lexeme))
	{
		token.type = KEYWORD;
		return token;
	}
	else if (isOperator(token.lexeme))
	{
		token.type = OPERATOR;
		return token;
	}
	else if (isSpecialCharacter(token.lexeme[0]))
	{
		token.type = SPECIAL_CHARACTER;
		return token;
	}

	else if (isdigit(token.lexeme[0]) && !constant)
	{
		printf("Error: Invalid number\n");
		return token;
	}
	else if (constant)
	{
		token.type = CONSTANT;
if( parentheses_count == 0)
{		
line_has_statement = 1;
}		return token;
	}
	else if(isIdentifier(token.lexeme))
	{
		token.type = IDENTIFIER;
		line_has_statement = 1;
		return token;
	}


	return token;
}
int isKeyword(const char * str)
{
	int i;
	for( i = 0; i < MAX_KEYWORDS; i++)
	{
		if(strcmp(str, keywords[i]) == 0)
		{
			return 1;
		}
	}
	return 0;
}

int isOperator(const char *str)
{
	if(strchr(operators, *str))
	{
		return 1;
	}
	return 0;
}

int isSpecialCharacter(char ch)
{
	if(strchr(specialCharacters, ch))
	{
		return 1;
	}
	return 0;
}

int isConstant( const char *str)
{	
	int i = 0;
	int dot_count = 0;
	int digit_count = 0;

	if(str[0] == '0' && (str[1] == 'b' || str[1] == 'B'))
	{
		i = 2;
		if( str[i] == '\0')
		{
			return 0;
		}

		while(str[i] != '\0')

		{
			if(str[i] != '0' && str[i] != '1')
			{
				return 0;
			}
			i++;
		}
		return 1;
	}
	if(str[0] =='0' && ( str[1] == 'x' || str[1] == 'X'))
	{
		i = 2;
		if( str[i] == '\0')
		{
			return 0;
		}

		while(str[i] != '\0')
		{
			if((str[i] < '0' || str[i] > '9') && ( str[i] < 'A' || str[i] > 'F') && ( str[i] < 'a' || str[i] > 'f'))
			{
				return 0;
			}
			i++;

		}
		return 1;
	}


	if(str[0] == '0' && str[1] !='\0')
	{	
		i = 1;
		while(str[i] != '\0')
		{
			if(str[i] < '0' || str[i] > '7')
			{
				return 0;
			}
			i++;
		}
		return 1;

	}

	while(str[i] != '\0')
	{
		if( isdigit(str[i]))
		{
			digit_count++;
		}
		else if( str[i] == '.')
		{
			dot_count++;
			if(dot_count > 1)
			{
				return 0;
			}
		}
		else
		{
			return 0;
		}
		i++;
	}
	return digit_count > 0;
}

int isIdentifier(const char *str)
{
	int i = 0;

	if(isalpha(str[0]) || str[0] == '_')
	{

	}
	else
	{
		return 0;
	}

	while(str[i] != '\0')
	{
		if ( isalpha(str[i]) || str[i] == '_' || isdigit(str[i]))
		{

		}
		else
		{
			return 0;
		}
		i++;
	}
	return 1;
}


