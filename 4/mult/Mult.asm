//sets r2 to zero
@R2
M=0


//check r1
@R1
D=M
@InfLoop
D;JEQ

//check r0
@R0
D=M
@infLoop
D;JEQ

//mult loop if both not zero
(mloop)
@R0
D=M
@R2
M=D+M
@R1
M=M-1
D=M
@mloop
D;JGT

(infLoop)
@infLoop
0;JMP
