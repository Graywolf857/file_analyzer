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

    if(file == NULL){
	printf("File does not exits");
	return 0;
    }else{
	while((c = fgetc(file)) != EOF){
	    stats->characters++;
	}
    }

    fclose(file);

    return 1;
}

int main(int argc, char *argv[]){

    FileStats stats;


    int c;

    if(analyze_file(argv[1], &stats) != 1){
	printf("Error: failed to analyze file");
    }else{
	printf("File Statistics\n---------------\nCharacters: %d\nWords: \nLines: \n", stats.characters);
    }

    return 0;
}
