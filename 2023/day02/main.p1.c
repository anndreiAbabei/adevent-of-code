#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

struct Group 
{
    int Red, Green, Blue;
};

int processLine(const char *line);
int getGameNumber(const char *line, size_t *gameNumberLen);
char **splitStrings(const char *line, char delimiter, size_t *numberOfItems);
void countColors(const char *str, struct Group *result);
char *trim(char *s);
bool stringStartsWith(const char *str, const char *pre)
{
    return strncmp(pre, str, strlen(pre)) == 0;
}

int main(void)
{
    const char *fp = "input.p1.txt";
    FILE *f = fopen(fp, "r");

    if(f == NULL)
    {
        fprintf(stderr, "File `%s` cound not be opened!\n", fp);
        return 1;
    }

    char * line = NULL;
    size_t len = 0;
    int sum = 0;
    
    while (getline(&line, &len, f) != -1) 
    {
        if(line == NULL)
            break;

        sum += processLine(line);
    } 

    printf("Result is %d\n", sum);

    free(line);
    fclose(f);

    return 0; 
}

int processLine(const char *line) 
{
    const char *game = "Game ";
    size_t gameLen = strlen(game);

    if (!stringStartsWith(line, game))
    {
        fprintf(stderr, "Line `%s` doesn't start with `%s`!\n", line, game);
        return 0;
    }

    size_t gameNumLen;
    int gameNum = getGameNumber(line, &gameNumLen);

    size_t strItems;
    char **strings = splitStrings(line + gameLen + gameNumLen + 1, ';', &strItems);
    struct Group max = { 
        .Red = 12, 
        .Green = 13, 
        .Blue = 14
    };
    struct Group result = {0};

    for(size_t i = 0; i <= strItems; i++)
    {
        countColors(strings[i], &result);

        bool isValid = result.Red <= max.Red &&
                       result.Green <= max.Green &&
                       result.Blue <= max.Blue;

        if(!isValid)
            return 0;
    }

    free(strings);

    return gameNum;
}

int getGameNumber(const char *line, size_t *gameNumberLen) 
{
    const char *game = "Game ";
    int num = 0;
    int numLen = 0;

    for (size_t i = strlen(game) ; line[i] != ':' ; i++)
    {
        if(isdigit(line[i]) == 0)
            break;

        int digit = line[i] - '0';

        num = num * 10 + digit;
        numLen++;
    }

    if(gameNumberLen != NULL)
        *gameNumberLen = numLen;

    return num;
}

char **splitStrings(const char *line, char delimiter, size_t *numberOfItems)
{
    size_t count = 0;
    size_t lineSize = strlen(line);
    char delim[2];
    delim[0] = delimiter;
    delim[1] = 0;

    for(size_t i = 0; i < lineSize; i++)
        if(line[i] == delimiter)
            count++;

    if(numberOfItems != NULL)
        *numberOfItems = count;

    char **result = malloc(sizeof(char*) * count);
    char *lineCopy = malloc(sizeof(char) * lineSize);

    if (result == NULL || lineCopy == NULL)
    {
        fprintf(stderr, "Cannot allocate delimiter memory. Download more RAM... LOL!\n");
        return 0;
    }

    strcpy(lineCopy, line);

    for (size_t i = 0; i < lineSize; i++)
        if(lineCopy[i] == '\n')
            lineCopy[i] = '\0';
    

    size_t idx  = 0;
    char* token = strtok(lineCopy, delim);

    while (token)
    {
        *(result + idx++) = strdup(token);
        token = strtok(0, delim);
    }

    *(result + idx) = 0;

    return result;
}

void countColors(const char *str, struct Group *result) 
{
    size_t nbItems;
    char **items = splitStrings(str, ',', &nbItems);

    for (size_t i = 0; i <= nbItems; i++)
    {
        const char *item = items[i];
        size_t itemLen = strlen(item);
        int value = 0;
        
        for (size_t chrIdx = 0; chrIdx < itemLen; chrIdx++)
        {
            if(item[chrIdx] == ' ')
                continue;

            if(isdigit(item[chrIdx]) != 0)
                value = value * 10 + (item[chrIdx] - '0');
            else if (stringStartsWith(item + chrIdx, "red"))
            {
                if(value > result->Red)
                    result->Red = value;
                break;
            }
            else if (stringStartsWith(item + chrIdx, "green"))
            {
                if(value > result->Green)
                    result->Green = value;
                break;
            }
            else if (stringStartsWith(item + chrIdx, "blue"))
            {
                if(value > result->Blue)
                    result->Blue = value;
                break;
            }
        }
    }
    
    free(items);
}
