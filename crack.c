#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "md5.h"

const int PASS_LEN = 20;        // Maximum any password will be
const int HASH_LEN = 33;        // Length of MD5 hash strings

void trim(char *arr);

// Given a target plaintext word, use it to try to find
// a matching hash in the hashFile.
// Get this function working first!
char * tryWord(char * plaintext, char * hashFilename) {      
    
    int length = strlen(plaintext);
    char *hashed = md5(plaintext, length);
    FILE *desFile = fopen(hashFilename, "r");

    if (desFile == NULL){
        printf("could not open file\n");
        exit(1);
    }
    char line[1000];
    char *result = NULL;

    while(fgets(line, 1000, desFile) != NULL){
        trim(line);
        
        if (strcmp(line,hashed) == 0){
            result = hashed;
            break;
        }
    }

    fclose(desFile);

    if (hashed == NULL){
        free(hashed);
    }

    return result;
}


int main(int argc, char *argv[])
{
    if (argc < 3) 
    {
        fprintf(stderr, "Usage: %s hash_file dict_file\n", argv[0]);
        exit(1);
    }
    FILE *dictionary = fopen(argv[2], "r");

    if (dictionary == NULL){
        printf("could not open file\n");
        exit(1);
    }

    char line[1000];
    int cracked = 0;
    while(fgets(line, 1000, dictionary) != NULL){
        trim(line);

        char *foundHash = tryWord(line, argv[1]);
        if ((foundHash) != NULL){
            printf("%s = %s\n", foundHash, line);
            cracked++;
            free(foundHash);
        }
    }
    printf("You carcked %d lines\n", cracked);
   
    fclose(dictionary);
}

void trim(char arr[]){
    int i = 0;

    while (arr[i] != '\0' && arr[i] != '\n'){
        i++;
    }
    arr[i] = '\0';
}