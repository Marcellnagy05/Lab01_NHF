#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// #region Defines
#define BASE 100000000
#define BASE_DIGITS 9
// #endregion

typedef struct bigInt
{
    int sign;
    unsigned int *digits;
    size_t length;
    size_t capacity;
    int *operatorIndexes;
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

bool isOperator(char c)
{
    if (c == '+' || c == '-' || c == '*' || c == '/')
        return true;
    return false;
}

bigInt *ReadBigIntFromFile(FILE *f)
{
    size_t tempBufferSize = 1024;
    size_t operatorBufferSize = 0;
    size_t length = 0;
    int opIndex = 0;
    char* tempBuffer = malloc(tempBufferSize);
    char *numBuffer = NULL;
    char *operatorBuffer = malloc(operatorBufferSize);
    int c;

    while ((c = fgetc(f)) != EOF && c != '\n' && !isspace(c))
    {
        if (length + 1 >= tempBufferSize)
        {
            tempBufferSize *= 2;
            tempBuffer = realloc(tempBuffer, tempBufferSize);
        }
        if (!isOperator((char)c))
        {
            tempBuffer[length++] = (char)c;
        }
        else if(isOperator((char)c)){
            opIndex = (int)length;
            operatorBufferSize += 1;
            operatorBuffer = realloc(operatorBuffer, operatorBufferSize + 1);
            operatorBuffer[operatorBufferSize - 1] = (char)c;

            numBuffer = realloc(numBuffer, tempBufferSize);
            memcpy(numBuffer,tempBuffer,length);
            tempBufferSize = 1024; 
            free(tempBuffer);
            tempBuffer = malloc(tempBufferSize);
        }
    }
    numBuffer[length] = '\0';
    operatorBuffer[operatorBufferSize] = '\0';

    int sign = 0;
    size_t start = 0;

    if (numBuffer[0] == '-')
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
    num->operatorIndexes = calloc(operatorBufferSize, sizeof(int));

    for(int i = 0; i < operatorBufferSize; i++){
        num->operatorIndexes[i] = opIndex;
    }

    for (long i = length; i > (long)start; i -= BASE_DIGITS)
    {
        long segmentStart = (i - BASE_DIGITS > (long)start) ? i - BASE_DIGITS : start;
        int segmentLength = i - segmentStart;
        char segment[BASE_DIGITS + 1];

        memcpy(segment, numBuffer + segmentStart, segmentLength);
        segment[segmentLength] = '\0';

        num->digits[num->length++] = atoi(segment);
    }

    free(numBuffer);
    return num;
}

bigInt **SeparateMainBigIntArr(bigInt *numbers){
    size_t numcounter = 0;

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

    bigInt *num = ReadBigIntFromFile(inputFile);
    int opIndex = num->operatorIndexes[0]; 
    printf("Operator index: %d", opIndex);
    int opIndexLength = sizeof(num->operatorIndexes) / sizeof(num->operatorIndexes[0]);
    bigInt *firstNum;

    printf("\n 1st op index: %d", num->operatorIndexes[0]);
    printf("\n 2nd op index: %d", num->operatorIndexes[1]);
    printf("\nIndexes count: %d", opIndexLength);

    // firstNum->sign = num->sign;
    // firstNum->length = (opIndex / BASE_DIGITS + 1) - BASE_DIGITS + 1;
    // firstNum->capacity = opIndex;
    // firstNum->digits = calloc(, sizeof(unsigned int));

    // bigInt *firstNum = malloc(opIndex * sizeof(bigInt));
    // memcpy(firstNum->digits, num->digits,opIndex * sizeof(unsigned int));

    printf("\n%d", firstNum->length);
    fclose(inputFile);
    freeBigInt(num);
    return 0;
}