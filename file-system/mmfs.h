#ifndef MEMORY_FS_H
#define MEMORY_FS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#define FILE_SIZE 1024
#define MAGIC_NUMBER 0xDEADBEEF

typedef struct {
    int magic;
    char data[FILE_SIZE - sizeof(int)];
} SharedMemory;


int create_memory_file(const char* filename);
int read_memory_file(const char* filename);
int write_to_memory(const char* filename, const char* message, int offset);
void demonstrate_memory_mapping();

#endif