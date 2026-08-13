#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler.h"
#define MAX_LABELS 100

typedef struct
{
    char name[20];
    int address;
} Label;

Label labels[MAX_LABELS];
int labelCount = 0;

int findLabel(char *name)
{
    for(int i = 0; i < labelCount; i++)
    {
        if(strcmp(labels[i].name, name) == 0)
            return labels[i].address;
    }
    return -1;
}

void compile(const char *inputFile, const char *outputFile)
{
    FILE *source, *bytecode;

    char line[100];
    char destVar[20], src1Var[20], src2Var[20];
    char op;
    int dest, src1, src2;
    int value, address;
    int instruction = 0;

    source = fopen(inputFile, "r");

    if(source == NULL)
    {
        printf("Error: Cannot open %s\n", inputFile);
        return;
    }

    /* ---------- PASS 1 ---------- */

    instruction = 0;
    labelCount = 0;

    while(fgets(line, sizeof(line), source))
    {
        char *comment = strchr(line, '%');
        if(comment)
            *comment = '\0';

        if(strlen(line) <= 1)
            continue;

        if(line[0] == '.')
        {
            sscanf(line, "%s", labels[labelCount].name);
            labels[labelCount].address = instruction;
            labelCount++;
        }
        else if(
            strncmp(line, "Read", 4) == 0 ||
            strncmp(line, "Write", 5) == 0 ||
            strncmp(line, "BAL", 3) == 0 ||
            strncmp(line, "BEQ", 3) == 0 ||
            strncmp(line, "BNE", 3) == 0 ||
            strncmp(line, "BLT", 3) == 0 ||
            strncmp(line, "BLE", 3) == 0 ||
            strncmp(line, "BGT", 3) == 0 ||
            strncmp(line, "BGE", 3) == 0 ||
            line[0] == '[' ||
            line[0] == 'x'
        )
        {
            instruction++;
        }
    }

    rewind(source);
    
    /* ---------- PASS 2 ---------- */

    bytecode = fopen(outputFile, "w");
    
    if (bytecode == NULL)
    {
        printf("Error: Cannot create program.byte\n");
        fclose(source);
        return;
    }

    instruction = 0;

    while (fgets(line, sizeof(line), source))
    {
        char *comment = strchr(line, '%');
        if (comment != NULL)
        {
            *comment = '\0';
        }

        if (strlen(line) <= 1)
            continue;

        if (line[0] == '.')
            continue;

        if (strncmp(line, "Read", 4) == 0)
        {
            sscanf(line, "Read %[^,], %d", destVar, &address);

            sscanf(destVar, "x%d", &dest);

            fprintf(bytecode, "%02X %02X %02X %02X\n",
                    5, dest, address, 0);
            instruction++;
        }

        else if (strncmp(line, "Write", 5) == 0)
        {
            sscanf(line, "Write %[^,], %d", destVar, &address);

            sscanf(destVar, "x%d", &dest);

            fprintf(bytecode, "%02X %02X %02X %02X\n",
                    6, dest, address, 0);
            instruction++;
        }

        else if (sscanf(line, "%19s = %d", destVar, &value) == 2)
        {
            sscanf(destVar, "x%d", &dest);

            fprintf(bytecode, "%02X %02X %02X %02X\n",
                    7, dest, value, 0);
            instruction++;
            
        }

        
        else if (sscanf(line, "%s = [%[^]]]", destVar, src1Var) == 2)
        {
            sscanf(destVar, "x%d", &dest);

            if(src1Var[0] == 'x')
            {
                sscanf(src1Var, "x%d", &src1);
                fprintf(bytecode, "%02X %02X %02X %02X\n",
                        5, dest, src1, 0);
                instruction++;
            }
            else
            {
                src1 = atoi(src1Var);
                fprintf(bytecode, "%02X %02X %02X %02X\n",
                        13, dest, src1, 0);
                instruction++;
            }
        }


       else if (line[0] == '[' && sscanf(line, "[%[^]]] = %19s", destVar, src1Var) == 2)
        {
            sscanf(destVar, "x%d", &dest);
            sscanf(src1Var, "x%d", &src1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    6,
                    dest,
                    src1,
                    0);
            instruction++;
        }

        else if(strncmp(line, "BAL", 3) == 0)
        {
            char label[20];

            sscanf(line, "BAL %s", label);

            int target = findLabel(label);
            
            int offset = target - (instruction + 1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    16,
                    0,
                    0,
                    (unsigned char)offset);

            instruction++;
        }

        else if(strncmp(line, "BEQ", 3) == 0)
        {
            char label[20];

            sscanf(line, "BEQ %s", label);

            int target = findLabel(label);

            int offset = target - (instruction + 1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    17,
                    0,
                    0,
                    (unsigned char)offset);

            instruction++;
        }

        else if(strncmp(line, "BNE", 3) == 0)
        {
            char label[20];

            sscanf(line, "BNE %s", label);
            label[strcspn(label, "\r\n")] = '\0';

            int target = findLabel(label);

            int offset = target - (instruction + 1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    18,
                    0,
                    0,
                    (unsigned char)offset);

            instruction++;
        }

        else if(strncmp(line, "BLT", 3) == 0)
        {
            char label[20];

            sscanf(line, "BLT %s", label);
            label[strcspn(label, "\r\n")] = '\0';

            int target = findLabel(label);

            int offset = target - (instruction + 1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    19,
                    0,
                    0,
                    (unsigned char)offset);

            instruction++;
        }

        else if(strncmp(line, "BLE", 3) == 0)
        {
            char label[20];

            sscanf(line, "BLE %s", label);
            label[strcspn(label, "\r\n")] = '\0';

            int target = findLabel(label);

            int offset = target - (instruction + 1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    20,
                    0,
                    0,
                    (unsigned char)offset);

            instruction++;
        }

        else if(strncmp(line, "BGT", 3) == 0)
        {
            char label[20];

            sscanf(line, "BGT %s", label);
            label[strcspn(label, "\r\n")] = '\0';

            int target = findLabel(label);

            int offset = target - (instruction + 1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    21,
                    0,
                    0,
                    (unsigned char)offset);
                        instruction++;
                    }

        else if(strncmp(line, "BGE", 3) == 0)
        {
            char label[20];

            sscanf(line, "BGE %s", label);
            label[strcspn(label, "\r\n")] = '\0';

            int target = findLabel(label);

            int offset = target - (instruction + 1);

            fprintf(bytecode,
                    "%02X %02X %02X %02X\n",
                    22,
                    0,
                    0,
                    (unsigned char)offset);

            instruction++;
        }

        else if (sscanf(line,
                "%19s = %19s %c %19s",
                destVar,
                src1Var,
                &op,
                src2Var) == 4)
        {
            sscanf(destVar, "x%d", &dest);
            sscanf(src1Var, "x%d", &src1);

            if ((src2Var[0] >= '0' && src2Var[0] <= '9') ||
    src2Var[0] == '-')
            {
                src2 = atoi(src2Var);

                switch(op)
                {
                    case '+':
                        fprintf(bytecode, "%02X %02X %02X %02X\n", 9, dest, src1, (unsigned char)src2);
                        instruction++;
                        break;

                    case '-':
                        fprintf(bytecode, "%02X %02X %02X %02X\n",10, dest, src1, (unsigned char)src2);
                        instruction++;
                        break;

                    case '*':
                        fprintf(bytecode, "%02X %02X %02X %02X\n", 11, dest, src1, (unsigned char)src2);
                        instruction++;
                        break;

                    case '/':
                        fprintf(bytecode, "%02X %02X %02X %02X\n",12, dest, src1, (unsigned char)src2);
                        instruction++;
                        break;
                }
            }

            else
            {
                sscanf(src2Var,"x%d",&src2);

                switch(op)
                {
                    case '+':
                        fprintf(bytecode, "%02X %02X %02X %02X\n",1, dest, src1, src2);
                        instruction++;
                        break;

                    case '-':
                        fprintf(bytecode, "%02X %02X %02X %02X\n",2, dest, src1, src2);
                        instruction++;
                        break;

                    case '*':
                        fprintf(bytecode, "%02X %02X %02X %02X\n",3, dest, src1, src2);
                        instruction++;
                        break;

                    case '/':
                        fprintf(bytecode, "%02X %02X %02X %02X\n", 4, dest, src1, src2);
                        instruction++;
                        break;
                }
            }
        }
    }

    
    fprintf(bytecode, "00 00 00 00\n");

    fclose(source);
    fclose(bytecode);

    printf("Compilation Successful.\n");
}
