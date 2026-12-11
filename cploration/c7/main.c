/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] $Eames$
 * [TERM] FALL $2026$
 * 
 ****************************************/
#include "parser.h"
#include "symtable.h"
#include <stdio.h>

int main(int argc, const char *argv[])
{		

	if(argc < 2){
		printf("No arguments passed");
	}else{
		FILE *file= fopen(argv[1],"r");
		if (file== NULL){
			printf("Error opening file\n");
				return 1;
		}
		parse(file);
		symtable_print_labels();
		fclose(file);
	}
			
}


