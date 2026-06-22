#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct
{
    int characters;
    int words;
    int lines;
} FileStats;

int analyze_file(const char *filename, FileStats *stats){

    FILE *file = fopen(filename, "r");

    int c;

    char line[256];

    if(file == NULL){
	printf("Error: could not open file\n");
	return 0;
    }else{
	while((c = fgetc(file)) != EOF){
	    if(isspace((unsigned char) c) != 0){
		stats->words++;
	    }
	    stats->characters++;
	}
	rewind(file);
	while(fgets(line, sizeof(line), file) != NULL){
	    stats->lines++;
	}
	rewind(file);
    }

    fclose(file);

    return 1;
}

int main(int argc, char *argv[]){

    FileStats stats;

    if(argv[1] == NULL){
	printf("Usage: file_analyzer <filename>\n");
	return 1;
    }

    int c;

    if(analyze_file(argv[1], &stats) != 1){
	printf("Undefined error\n");
    }else{
	printf("File Statistics\n---------------\nCharacters: %d\nWords: %d\nLines: %d\n", stats.characters, stats.words, stats.lines);
    }

    return 0;
}
