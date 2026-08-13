#include <stdio.h>
#include "memory.h"

unsigned char Instruction[256];
unsigned char Data[256];

void initialize(const char *programByteFile,
                const char *dataFileName)
{
    FILE *programFile;
    FILE *dataFile;

    int value;
    int index = 0;

    for(int i = 0; i < 256; i++)
        Instruction[i] = 0;

    for(int i = 0; i < 256; i++)
        Data[i] = 0;

    programFile = fopen(programByteFile, "r");

    if(programFile == NULL)
    {
        printf("Error: program.byte not found\n");
        return;
    }

    while(fscanf(programFile, "%x", &value) == 1)
    {
        if(index < 256)
            Instruction[index++] = (unsigned char)value;
    }

    fclose(programFile);

    dataFile = fopen(dataFileName, "r");

    if(dataFile != NULL)
    {
        index = 0;
        while(fscanf(dataFile, "%x", &value) == 1)
        {
            if(index < 256)
                Data[index++] = (unsigned char)value;
        }

        fclose(dataFile);
    }
}

void finalize(const char *dataFileName)
{
    FILE *dataFile;

    dataFile = fopen(dataFileName, "w");

    if(dataFile == NULL)
    {
        printf("Error: Cannot write data.byte\n");
        return;
    }

    for(int i = 0; i < 256; i++)
    {
        fprintf(dataFile, "%02X ", Data[i]);

        if((i + 1) % 16 == 0)
            fprintf(dataFile, "\n");
    }

    fclose(dataFile);
}
