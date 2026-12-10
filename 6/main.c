/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] $Eames$
 * [TERM] FALL $2026$
 * 
 ****************************************/
#include "parser.h"
#include <stdio.h>
#include "error.h"

int main(int argc, const char *argv[])
{		


	if(argc != 2){
		exit_program(EXIT_INCORRECT_ARGUMENTS, argv[0]);
	}else{
		FILE *file= fopen(argv[1],"r");
		if (file== NULL){
			exit_program(EXIT_CANNOT_OPEN_FILE, argv[1]);
		}
		instruction *instructions = malloc(MAX_INSTRUCTIONS * sizeof(instruction));
		if (instructions == NULL) {
			fclose(file);
			fputs("ERROR: Could not allocate instruction storage\n", stderr);
			return EXIT_FAILURE;
		}

		int instruction_count = parse(file, instructions);
		
		fclose(file);

		assemble(argv[1], instructions, instruction_count);

		for (int i = 0; i < instruction_count; i++) {
			const instruction *instr = &instructions[i];
			if (instr->type == A_type && !instr->kind.a.is_addr) {
				free(instr->kind.a.operand.label);
			}
		}
		
		free(instructions);
	}
			
}


