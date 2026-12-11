/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] $YOUR_NAME$
 * [TERM] FALL $YEAR$
 * 
 ****************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_LINE_LENGTH  200
#define MAX_LABEL_LENGTH (MAX_LINE_LENGTH - 2)

/** function prototypes **/
char *strip(char *s);

void parse(FILE * file);

bool is_Atype(const char *s);
bool is_Ctype(const char *s);
bool is_Label(const char *s);


char *extract_label(const char *line, char* label);

/** variable declarations **/

typedef int16_t hack_addr;
typedef int16_t opcode;

enum instr_type {
	
	Invalid = -1,
	A_type,
	C_type,


};

typedef struct c_instruction {
	
	opcode a:1;
	opcode dest:3;
	opcode jump:3;
	opcode comp:6;
	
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
	}a_or_c;
	enum instr_type type;
	
	
}instruction;