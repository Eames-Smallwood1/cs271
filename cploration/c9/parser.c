/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] $YOUR_NAME$
 * [TERM] FALL $YEAR$
 * 
 ****************************************/
#include "parser.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "symtable.h"
#include "error.h"
#include "hack.h"

instruction instr;

/* Function: strip
 * -------------
 * remove whitespace and comments from a line
 *
 * s: the char* string to strip
 *
 * returns: the stripped char* string
 */
 
 
char *strip(char *s) {
    int len = strlen(s) + 1;
    int i = 0;

    char s_new[len];

    for (char *s2 = s; *s2; s2++) {
        if (s2[0] == '/' && s2[1] == '/') {
            break;
        } else if (!isspace((unsigned char)*s2)) {
            s_new[i++] = *s2;
        }
    }

    s_new[i] = '\0';
    strcpy(s, s_new);

    return s;
}

/* Function: parse
 * -------------
 * iterate each line in the file and strip whitespace and comments. 
 *
 * file: pointer to FILE to parse
 *
 * returns: nothing
 */
void parse(FILE * file){
    char line[MAX_LINE_LENGTH];
    unsigned int instr_num = 0;
    unsigned int line_num = 0;
	add_predefined_symbols();
    while (fgets(line, sizeof line, file) != NULL) {
        line_num++;
        if (instr_num > MAX_INSTRUCTIONS) {
            exit_program(EXIT_TOO_MANY_INSTRUCTIONS, MAX_INSTRUCTIONS + 1u);
        }

        strip(line);
        if (*line == '\0') {
            continue;
        }
        if (is_Label(line)) {
            char label[MAX_LABEL_LENGTH];
            extract_label(line, label);
            if (!isalpha((unsigned char)label[0])) {
                exit_program(EXIT_INVALID_LABEL, line_num, label);
            }
            if (symtable_find(label) != NULL) {
                exit_program(EXIT_SYMBOL_ALREADY_EXISTS, line_num, label);
            }
            symtable_insert(label, instr_num);
            continue;
        }

        char inst_type = 'C';
        if (is_Atype(line)) {
            inst_type = 'A';
			if (!parse_A_instruction(line, &instr.kind.a)){
				exit_program(EXIT_INVALID_A_INSTR, line_num, line);
				}
			instr.type = A_type;
        }
        //printf("%u: %c  %s\n", instr_num, inst_type, line);
        instr_num++;
    }
}

bool is_Atype(const char *line){
	if(line[0] == '@'){
		return true;
	}
	else{
		return false;
	}
}

bool is_Label(const char *line){
	size_t length = strlen(line);
	return length >= 2 && line[0] == '(' && line[length - 1] == ')';
}

bool is_Ctype(const char *line){
	if(is_Label(line) == false && is_Atype(line) == false){
		return true;
	}
	else{
		return false;
	}
}

char *extract_label(const char *line, char* label){
	
	int start = 1;
	int len = strlen(line) - 1;
	int i = 0;
	
	for(;start < len ; start++){
		label[i] = line[start];
		i++;
	}
	label[i] = '\0';
	
	return label;
	
	
}

void add_predefined_symbols(){
	for(int i = 0;i<NUM_PREDEFINED_SYMBOLS;i++){
		predefined_symbol t = predefined_symbols[i];
		symtable_insert(t.name,t.address);
	}
}	

bool parse_A_instruction(const char *line, a_instruction *instr){
	
	char *s = (char*)malloc(strlen(line));
	strcpy(s,line + 1);
	char *s_end = NULL;
	long result = strtol(s, &s_end, 10);
	if(s == s_end){
		instr->operand.label = malloc(strlen(s) + 1);
		strcpy(instr->operand.label, s);
		instr->is_addr = false;
	}
	else if (*s_end != 0) {
		free(s);
		return false;
	}
	else {
		instr->operand.address = result;
		instr->is_addr = true;
	}
	
	free(s);
	return true;
	
}
