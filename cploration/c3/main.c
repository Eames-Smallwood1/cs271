/****************************************
 * C-ploration 3 for CS 271
 * 
 * [NAME] Eames Smallwood
 * [TERM] FALL $YEAR$
 * 
 ****************************************/
 #include <stdio.h>
 #include <string.h> 
 #include <stdlib.h>
 #define MAX_LINE_LENGTH  200
 
 
int main(int argc, const char *argv[])

{
	
	if (argc!= 2){
		// if incorrect number of arguments
		printf("Usage: %s [filename]\n", argv[0]);
		exit(EXIT_FAILURE);

			
	}
		
	FILE *fin = fopen( argv[1], "r" );
	char out_file[256];
	

	if (fin == NULL){
		// no file
		perror("Unable to open file!");
		exit(EXIT_FAILURE);
		
	}

	strcpy(out_file,argv[1]);
	strcat(out_file,".echo");
	FILE *fout = fopen( out_file, "w+" );
	if (fout == NULL){
		// no file
		perror("Unable to open file!");
		exit(EXIT_FAILURE);
		
	}
	char line[MAX_LINE_LENGTH] = {0};
	unsigned int line_num = 0;
	
	while (fgets(line, sizeof(line), fin)) {
		line_num++;
		printf("[%04d] %s",line_num,line);
		fprintf(fout,"%s",line);
		
	}
	fclose(fout);
	fclose(fin);
	

	return 1;
}
