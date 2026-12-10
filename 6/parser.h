#ifndef __PARSER_H__
#define __PARSER_H__


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_LINE_LENGTH  200
#define MAX_LABEL_LENGTH (MAX_LINE_LENGTH - 2)
#define MAX_HACK_ADDRESS INT16_MAX
#define MAX_INSTRUCTIONS MAX_HACK_ADDRESS


/** function prototypes **/
char *strip(char *s);

void add_predefined_symbols();


bool is_Atype(const char *s);
bool is_Ctype(const char *s);
bool is_Label(const char *s);


char *extract_label(const char *line, char* label);

/** variable declarations **/

typedef int16_t hack_addr;
typedef uint16_t opcode;

enum instr_type {
	
	Invalid = -1,
	A_type,
	C_type,


};

typedef struct c_instruction {
	
	opcode a:1;
	opcode dest:4;
	opcode jump:4;
	opcode comp:7;
	
}c_instruction;


typedef struct a_instruction {
	
	union {
		hack_addr address;
		char *label;
	}operand;
	bool is_addr;
	
}a_instruction;



typedef struct instruction {
	
	union {
		a_instruction a;
		c_instruction c;
	}kind;
	enum instr_type type;
	
	
}instruction;

bool parse_A_instruction(const char *line, a_instruction *instr);

void parse_C_instruction(const char *line, c_instruction *instr, unsigned int line_num);

void assemble(const char * file_name, instruction* instructions, int num_instructions);

opcode instruction_to_opcode(c_instruction instr);

int parse(FILE *file, instruction *instructions);



#endif
