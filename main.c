#include <stdio.h>
#include "compiler.h"
#include "memory.h"
#include "processor.h"

int main(int argc, char *argv[])
{
    if(argc != 4)
    {
        printf("Usage: %s <program.txt> <program.byte> <data.byte>\n", argv[0]);
        return 1;
    }

    compile(argv[1], argv[2]);

    initialize(argv[2], argv[3]);

    reset();

    while (!end_of_simulation)
    {
        fetch();
        decode();
        execute();
    }

    finalize(argv[3]);
    
    printf("Program Executed Successfully.\n");

    return 0;
}
