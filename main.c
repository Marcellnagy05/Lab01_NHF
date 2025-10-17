#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// #region Defines
#define BASE 100000000
#define BASE_DIGITS 9
// #endregion
typedef enum TokenType
{
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_END
} TokenType;

typedef struct Token
{
    TokenType tokenType;
    char op;
    bigInt *num;
} Token;

typedef struct bigInt
{
    int sign;
    unsigned int *digits;
    size_t length;
    size_t capacity;
} bigInt;

// #region Functions
void freeBigInt(bigInt *num)
{
    if (num)
    {
        free(num->digits);
        free(num);
    }
}

bool isOperator(char c){
  if(c == '+' || c == '-' || c == '*' || c == '/'){

  }
} 

Token ReadTokens(FILE *f){
    Token t = {0};
    char c;

    do{
        c = fgetc(f);
    }while(isspace(c));

    if(c == EOF){
        t.tokenType = TOKEN_END;
        return t;
    }

    if(c == '+' || c == '-' || c == '/' || c == '*'){
        t.tokenType = TOKEN_OPERATOR;
        t.op = (char)c;
        return t;
    }

    ungetc(c,f);
    t.tokenType = TOKEN_NUMBER;
    t.num = ReadFromFile(f);
    return t;
}

bigInt *ReadFromFile(FILE *f)
{
    size_t bufferSize = 1024;
    size_t length = 0;
    char *buffer = malloc(bufferSize);
    int c;

    while ((c = fgetc(f)) != EOF && c != '\n' && !isspace(c))
    {
        if (length + 1 >= bufferSize)
        {
            bufferSize *= 2;
            buffer = realloc(buffer, bufferSize);
        }
        buffer[length++] = (char)c;
    }
    buffer[length] = '\0';

    int sign = 1;
    size_t start = 0;

    if (buffer[0] == '-')
    {
        sign = -1;
        start = 1;
    }

    size_t digitsCount = length - start;
    size_t calcCapacity = (digitsCount + BASE_DIGITS - 1) / BASE_DIGITS + 1;

    bigInt *num = malloc(sizeof(bigInt));
    num->sign = sign;
    num->length = 0;
    num->capacity = calcCapacity;
    num->digits = calloc(calcCapacity, sizeof(unsigned int));

    for (long i = length; i > (long)start; i -= BASE_DIGITS)
    {
        long segmentStart = (i - BASE_DIGITS > (long)start) ? i - BASE_DIGITS : start;
        int segmentLength = i - segmentStart;
        char segment[BASE_DIGITS + 1];

        memcpy(segment, buffer + segmentStart, segmentLength);
        segment[segmentLength] = '\0';

        num->digits[num->length++] = atoi(segment);
    }

    free(buffer);
    return num;
}
// #endregion

int main()
{
    FILE *inputFile = fopen("input.txt", "r");
    if (!inputFile)
    {
        perror("input.txt megnyitása sikertelen");
        return 1;
    }
    // #region Read from file
    // FILE *input = fopen("input.txt", "r");
    // FILE *output = fopen("output.txt", "w");

    // if (!input || !output)
    // {
    //     printf("File opening failed!");
    //     return 1;
    // }
    // fclose(input);
    // fclose(output);
    // #endregion
    bigInt *num = ReadFromFile(inputFile);

    for (int i = num->length - 1; i >= 0; i--)
    {
        if (i == (int)num->length - 1)
        {
            // az utolsó blokk (legmagasabb) -> nincs előzéró
            printf("[%u]", num->digits[i]);
        }
        else
        {
            // a többi blokk -> mindig BASE_DIGITS számjegy, nullával feltöltve
            printf("[%0*u]", BASE_DIGITS, num->digits[i]);
        }
    }
    printf("\n");

    fclose(inputFile);
    freeBigInt(num);
    return 0;
}