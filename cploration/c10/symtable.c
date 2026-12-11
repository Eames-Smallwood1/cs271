#include "symtable.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

 Symbol *hashArray[SYMBOL_TABLE_SIZE]; 
 
 int hash(char *key){
	 
	unsigned long hash = 5381;
    int c;

    while ((c = (unsigned char)*key++))
        hash = ((hash << 5) + hash) + c;

    return (int)(hash % SYMBOL_TABLE_SIZE);
}
 
 struct Symbol *symtable_find(char * key){
	 
	 int hashIndex = hash(key);
	 while(hashArray[hashIndex] != NULL) {
	
      if(strcmp(hashArray[hashIndex]->name, key) == 0){
         return hashArray[hashIndex]; 
	  }
      ++hashIndex;
		
      hashIndex %= SYMBOL_TABLE_SIZE;
   }        
	
   return NULL;        

 }
 
 void symtable_insert(char* key, hack_addr addr){
	 
	 struct Symbol *item = (struct Symbol*) malloc(sizeof(struct Symbol));
	 if (item == NULL) {
	     fputs("ERROR: Could not allocate symbol\n", stderr);
	     exit(EXIT_FAILURE);
	 }
	 item->address = addr;
	 item->name = malloc(strlen(key) + 1);
	 if (item->name == NULL) {
	     free(item);
	     fputs("ERROR: Could not allocate symbol name\n", stderr);
	     exit(EXIT_FAILURE);
	 }
	 strcpy(item->name, key);
	 
	 int hashIndex = hash(key);
	 
	while (hashArray[hashIndex] != NULL) {
      //go to next cell
      ++hashIndex;
		
      //wrap around the table
      hashIndex %= SYMBOL_TABLE_SIZE;
   }
	
   hashArray[hashIndex] = item;
}

void symtable_display_table(){
	
	int i = 0;
	
	for(i = 0; i<SYMBOL_TABLE_SIZE; i++) {
	
        if(hashArray[i] != NULL)
			printf(" (%s,%d)",hashArray[i]->name,hashArray[i]->address);
		else
			printf(" ~~ ");
   }
	
   printf("\n");
	
}

void symtable_print_labels() {
    for (int i = 0; i < SYMBOL_TABLE_SIZE; i++) {
        const Symbol *entry = hashArray[i];
        if (entry != NULL) {
            printf("{%s,%d}\n", entry->name, entry->address);
        }
    }
}
