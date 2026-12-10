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
 * returns: number of parsed instructions
 */
int parse(FILE * file, instruction *instructions){
    char line[MAX_LINE_LENGTH];
    unsigned int instr_num = 0;
    unsigned int line_num = 0;
	add_predefined_symbols();
    while (fgets(line, sizeof line, file) != NULL) {
        line_num++;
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

        if (instr_num >= MAX_INSTRUCTIONS) {
            exit_program(EXIT_TOO_MANY_INSTRUCTIONS, (unsigned int)MAX_INSTRUCTIONS);
        }

        instruction instr = {0};
        if (is_Atype(line)) {
            if (!parse_A_instruction(line, &instr.kind.a)) {
                exit_program(EXIT_INVALID_A_INSTR, line_num, line);
            }
            instr.type = A_type;
            if (instr.kind.a.is_addr) {
                printf("A: %d\n", instr.kind.a.operand.address);
            } else {
                printf("A: %s\n", instr.kind.a.operand.label);
            }
        } else {
            parse_C_instruction(line, &instr.kind.c, line_num);
            instr.type = C_type;
            printf("C: d=%d, c=%d, j=%d\n", instr.kind.c.dest,
                   instr.kind.c.comp, instr.kind.c.jump);
        }
        instructions[instr_num++] = instr;
    }
	return instr_num;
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


void parse_C_instruction(const char *line, c_instruction *instr, unsigned int line_num) {
    char parts[MAX_LINE_LENGTH];
    strcpy(parts, line);
    char *jump = strchr(parts, ';');
    if (jump != NULL) {
        *jump++ = '\0';
    }

    char *dest = NULL;
    char *comp = strchr(parts, '=');
    if (comp != NULL) {
        *comp++ = '\0';
        dest = parts;
    } else {
        comp = parts;
    }

    int a = 0;
	
	dest_id d_id = str_to_destid(dest);
    comp_id c_id = str_to_compid(comp, &a);
    jump_id j_id = str_to_jumpid(jump);

    if (d_id == DEST_INVALID) {
        exit_program(EXIT_INVALID_C_DEST, line_num, line);
    }

    if (c_id == COMP_INVALID) {
        exit_program(EXIT_INVALID_C_COMP, line_num, line);
    }

    if (j_id == JMP_INVALID) {
        exit_program(EXIT_INVALID_C_JUMP, line_num, line);
    }


    instr->jump = j_id;
    instr->comp = c_id & 0x3f;
    instr->dest = d_id;
    instr->a = a;
	
}

void assemble(const char * file_name, instruction* instructions, int num_instructions){

    char *hackName = malloc(strlen(file_name)+6);
    hackName = strcpy(hackName,file_name);
    opcode word;
    strcat(hackName, ".hack");
    FILE *hackFile = fopen(hackName,"w");
    hack_addr var_address = 16;
    
    for(int i = 0; i < num_instructions;i++){
        const instruction *instr = &instructions[i];

        //A-Type
       if (instr->type == A_type){

            //address
            if(instructions[i].kind.a.is_addr){
                word = (opcode)instr->kind.a.operand.address;
            }//label
            else{

                char *label = instr->kind.a.operand.label;
                Symbol *symbol = symtable_find(label);
            
                if(symbol != NULL){  //in
                    word = symbol ->address;
                }
              
                else{ //out
                    symtable_insert(label,var_address);
                    word = var_address;
                    var_address++;
                }

            }

       } else if (instructions[i].type == C_type){

        word = instruction_to_opcode(instr->kind.c);

       }
       
       fprintf(hackFile, "%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n",OPCODE_TO_BINARY(word));

    }
    fclose(hackFile);
   

}

opcode instruction_to_opcode(c_instruction instr){

    opcode op = 0;

    op |= (7 << 13); //c inst
    op |= (instr.a << 12); //a
    op |= (instr.comp << 6); //comp
    op |= (instr.dest << 3);
    op |= (instr.jump);

    return op;
     
}
