#include <stdio.h>
#include "processor.h"
#include "memory.h"

int Register[256];
int PC;
int opcode;
int dest;
int src1;
int src2;
int end_of_simulation;
int Z = 0;
int N = 0;
int C = 0;
int V = 0;

void reset()
{
    int i;

    for(i = 0; i < 256; i++)
        Register[i] = 0;

    PC = 0;
    opcode = 0;
    dest = 0;
    src1 = 0;
    src2 = 0;
    end_of_simulation = 0;
}

void fetch()
{
    opcode = (unsigned char)Instruction[PC];
    dest   = (unsigned char)Instruction[PC + 1];
    src1   = (unsigned char)Instruction[PC + 2];

    src2 = (signed char)Instruction[PC + 3];

    PC += 4;
}

void decode()
{
    /* Empty for Lab 1 */
}

void execute()
{
    switch(opcode)
    {
        case 0:
            end_of_simulation = 1;
            break;

        case 1: /*ADD*/
        {
            unsigned int a = Register[src1];
            unsigned int b = Register[src2];

            int result = Register[src1] + Register[src2];

            Register[dest] = result;

            Z = (result == 0);
            N = (result < 0);

            C = (result < (int)a || result < (int)b);

            V = (((Register[src1] >= 0) &&
                (Register[src2] >= 0) &&
                (result < 0))
            ||
                ((Register[src1] < 0) &&
                (Register[src2] < 0) &&
                (result >= 0)));

            break;
        }

        case 2:  /* SUBTRACT */
        {
            int result = Register[src1] - Register[src2];

            Register[dest] = result;

            Z = (result == 0);
            N = (result < 0);

            C = (Register[src1] >= Register[src2]);

            V = (((Register[src1] >= 0) &&
                (Register[src2] < 0) &&
                (result < 0))
            ||
                ((Register[src1] < 0) &&
                (Register[src2] >= 0) &&
                (result >= 0)));

            break;
        }

        case 3:
        {
            int result = Register[src1] * Register[src2];

            Register[dest] = result;

            Z = (result == 0);
            N = (result < 0);

            break;
        }

        case 4:
        {
            if(Register[src2] != 0)
            {
                int result = Register[src1] / Register[src2];

                Register[dest] = result;

                Z = (result == 0);
                N = (result < 0);
            }
            else
            {
                printf("Error: Division by zero\n");
                Register[dest] = 0;
            }

            break;
        }

        case 5:
            Register[dest] = Data[src1];
            break;

        case 6:
            Data[src1] = Register[dest];
            break;

        case 7:     /* DATA MOVEMENT */
            Register[dest] = src1;
        break;

        /* ADD with constant */
        case 9:
        {
            unsigned int a = Register[src1];
            unsigned int b = (unsigned int)src2;

            int result = Register[src1] + src2;

            Register[dest] = result;

            Z = (result == 0);
            N = (result < 0);

            C = (result < (int)a || result < (int)b);

            V = (((Register[src1] >= 0) &&
                (src2 >= 0) &&
                (result < 0))
            ||
                ((Register[src1] < 0) &&
                (src2 < 0) &&
                (result >= 0)));

            break;
        }

        /* SUBTRACT with constant */
        case 10:
        {
            int result = Register[src1] - src2;

            Register[dest] = result;

            Z = (result == 0);
            N = (result < 0);

            C = (Register[src1] >= src2);

            V = (((Register[src1] >= 0) &&
                (src2 < 0) &&
                (result < 0))
            ||
                ((Register[src1] < 0) &&
                (src2 >= 0) &&
                (result >= 0)));

            break;
        }

        /* MULTIPLY with constant */
        case 11:
        {
            int result = Register[src1] * src2;

            Register[dest] = result;

            Z = (result == 0);
            N = (result < 0);

            break;
        }

        /* DIVIDE with constant */
        case 12:
        {
            if(src2 != 0)
            {
                int result = Register[src1] / src2;

                Register[dest] = result;

                Z = (result == 0);
                N = (result < 0);
            }
            else
            {
                printf("Error: Division by zero\n");
                Register[dest] = 0;
            }

            break;
        }

        /* BAL */
        case 16:     
            PC = PC + src2 * 4;
            break;

        /* BEQ */
        case 17:      
            if(Z)
                PC = PC + src2 * 4;
            break;

        /* BNE */
        case 18:      
            if(!Z)
                PC += src2 * 4;
            break;

        /* BLT */
        case 19:      
            if(N)
                PC += src2 * 4;
            break;

        /* BLE */
        case 20:      
            if(N || Z)
                PC += src2 * 4;
            break;

        /* BGT */
        case 21:      
            if(!N && !Z)
                PC += src2 * 4;
            break;
            
        /* BGE */
        case 22:      
            if(!N)
                PC += src2 * 4;
            break;

        default:
            printf("Invalid Opcode: %d\n", opcode);
            end_of_simulation = 1;
            break;
    }
}
