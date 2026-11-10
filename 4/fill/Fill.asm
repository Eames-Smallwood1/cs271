(keyboard)
	@KBD
	D=M

(setfill)
	@WHITE
	D;JEQ
	
	@R1
	M=-1
	@loopy
	0;JMP 
	
(WHITE)
	@R1
	M=0

(loopy)
	//stores screenr2
	@SCREEN
	D=A
	@R2
	M=D
(FILL)
	// gets value from setfill
	@R1
	D=M
	
	//puts current screen address A 
	@R2
	A=M
	M=D
	
	//iterates cycle
	@R2
	M=M+1
	
	//checks screen full 
	
	D=M
	
	@KBD
	D=D-A
	@FILL
	D;JLT
	@keyboard
	0;JMP
	
	









