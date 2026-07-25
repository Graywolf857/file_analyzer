#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*this is a test comment*/
typedef struct
{
    int characters;
    int words;
    int lines;
    int numbers;
    int letters;
} FileStats;

int
analyze_file(const char *filename, FileStats *stats);

int
main(int argc, char *argv[]){

    FileStats stats = {0};


    if(argc < 2){
        printf("Usage: file_analyzer <filename>\n");
        return 1;
    }


    if(analyze_file(argv[1], &stats) != 1){
        printf("Undefined error\n");
    }else{
        printf("File Statistics\n---------------\nCharacters: %d\nWords: %d\nLines: %d\nNumbers: %d\nLetters: %d\n", stats.characters, stats.words, stats.lines, stats.numbers, stats.letters);
    }

    return 0;
}

int
analyze_file(const char *filename, FileStats *stats){

    FILE *file = fopen(filename, "r");

    int c;

    char line[256];

    int in_word = 0;

    if(file == NULL){
        printf("Error: could not open file\n");
        return 0;
    }
    while((c = fgetc(file)) != EOF){
        if(isspace((unsigned char) c)){
            in_word = 0;
        }else if(in_word == 0){
            stats->words++;
            in_word = 1;
        }
        if(isdigit((unsigned char) c) != 0){
            stats->numbers++;
        }
        if(isalpha((unsigned char) c) != 0){
            stats->letters++;
        }
        stats->characters++;
    }
    rewind(file);
    while(fgets(line, sizeof(line), file) != NULL){
        stats->lines++;

    }

    fclose(file);

    return 1;
}
