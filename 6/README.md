# Hack Assembler

`main.c` is the driver program. Build it and run it with the `.asm` file you want to convert.

example
```powershell
gcc main.c parser.c symtable.c error.c -o assembler.exe
.\assembler.exe add\Add.asm
```

This creates `add\Add.asm.hack`.
