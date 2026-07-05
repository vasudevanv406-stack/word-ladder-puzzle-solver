#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 1000
#define WORD_LEN 20

char dictionary[MAX][WORD_LEN];
int dictSize = 0;

// check one letter difference
int oneLetterDiff(char *a, char *b)
{
    int count = 0;
    int lenA = strlen(a);
    int lenB = strlen(b);

    // words must be same length
    if(lenA != lenB)
        return 0;

    for(int i = 0; i < lenA; i++)
    {
        if(a[i] != b[i])
            count++;
    }

    return count == 1;
}

// load dictionary from file
void loadDictionary()
{
    FILE *fp = fopen("dictionary.txt", "r");

    if(fp == NULL)
    {
        printf("Dictionary file not found.\n");
        exit(1);
    }

    while(fscanf(fp, "%s", dictionary[dictSize]) != EOF)
    {
        dictSize++;
    }

    fclose(fp);
}

// convert to lowercase
void toLowerCase(char *word)
{
    for(int i = 0; word[i]; i++)
    {
        word[i] = tolower(word[i]);
    }
}

// main BFS logic
void wordLadder(char *start, char *end)
{
    int visited[MAX] = {0};
    int parent[MAX];
    int queue[MAX];
    int front = 0, rear = 0;
    int found = 0;

    for(int i = 0; i < dictSize; i++)
        parent[i] = -1;

    // check if start & end exist
    int startFound = 0, endFound = 0;

    for(int i = 0; i < dictSize; i++)
    {
        if(strcmp(dictionary[i], start) == 0)
            startFound = 1;

        if(strcmp(dictionary[i], end) == 0)
            endFound = 1;
    }

    if(!startFound || !endFound)
    {
        printf("Start or End word not in dictionary.\n");
        return;
    }

    // push start word into queue
    for(int i = 0; i < dictSize; i++)
    {
        if(strcmp(dictionary[i], start) == 0)
        {
            queue[rear++] = i;
            visited[i] = 1;
        }
    }

    // BFS
    int endWordIndex = -1;
    while(front < rear)
    {
        int current = queue[front++];

        if(strcmp(dictionary[current], end) == 0)
        {
            found = 1;
            endWordIndex = current;
            break;
        }

        for(int i = 0; i < dictSize; i++)
        {
            if(!visited[i] && oneLetterDiff(dictionary[current], dictionary[i]))
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    // print result
    if(found)
    {
        printf("Shortest Path:\n");

        int path[MAX];
        int count = 0;
        int current = endWordIndex;

        // store path
        while(current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        // print correct order
        for(int i = count - 1; i >= 0; i--)
        {
            printf("%s\n", dictionary[path[i]]);
        }
    }
    else
    {
        printf("No transformation found.\n");
    }
}

// main function
int main()
{
    char start[WORD_LEN], end[WORD_LEN];

    printf("Enter start word: ");
    scanf("%s", start);

    printf("Enter end word: ");
    scanf("%s", end);

    toLowerCase(start);
    toLowerCase(end);

    loadDictionary();

    printf("Loaded words: %d\n", dictSize); // debug

    wordLadder(start, end);

    return 0;
}