#ifndef MEMORY_H
#define MEMORY_H

extern unsigned char Instruction[256];
extern unsigned char Data[256];

void initialize(const char *programByteFile,
                const char *dataFileName);
void finalize(const char *dataFileName);

#endif
