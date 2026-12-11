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
	char line[MAX_LINE_LENGTH]= "";
	//char inst_type = ' ';
	hack_addr address = 0;
	while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
		strip(line);
		if(*line == '\0'){
			continue;
		}
		else{
			if(is_Atype(line)){
				address++;
				//inst_type = 'A';
			}else if(is_Label(line)){
				
				char label[MAX_LABEL_LENGTH] = {0};
				strcpy(line,extract_label(line,label));
				symtable_insert(label,address);
				//inst_type = 'L';
			}else if(is_Ctype(line)){
				//inst_type = 'C';
				address++;
			}
			//printf("%c  %s\n",inst_type,line);
		}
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
	int arrLen = strlen(line) - 1;
	if(line[0] == '(' && line[arrLen] == ')'){
		return true;
	}
	else{
		return false;
	}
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
	