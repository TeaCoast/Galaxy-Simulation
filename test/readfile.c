#include <stdio.h>
#include <stdlib.h>

// read a file and return its contents 
#define SUCCESS 0
#define FAILURE 1
int readFile(char* filepath, char** ptext, int* psize) {
    FILE *file = fopen(filepath, "r");
    
    if (file == NULL) {
        return FAILURE; 
    }

    // get file size
    fseek(file, 0, SEEK_END);
    *psize = ftell(file);
    fseek(file, 0, SEEK_SET);

    // read the file and store in text
    *ptext = (char*)malloc(*psize);
    fread(*ptext, 1, *psize, file);

    // cleanup
    fclose(file);

    return SUCCESS;
}

int main() {
    int size;
    char* text;
    if (readFile("text.txt", &text, &size) == FAILURE) {
        printf("failed to read file");
        return 1;
    }

    printf(text);

    printf("%i\n", size);

    // free text
    free(text);

    return 0;
}