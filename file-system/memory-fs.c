#include "mmfs.h"

int create_memory_file(const char* filename) {
    int fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) {
        perror("Failed to create file");
        return -1;
    }
    
    if (ftruncate(fd, FILE_SIZE) == -1) {
        perror("Failed to set file size");
        close(fd);
        return -1;
    }
    
    SharedMemory* mapped = mmap(NULL, FILE_SIZE, PROT_READ | PROT_WRITE, 
                                MAP_SHARED, fd, 0);
    if (mapped == MAP_FAILED) {
        perror("Failed to map memory");
        close(fd);
        return -1;
    }
    

    mapped->magic = MAGIC_NUMBER;
    strcpy(mapped->data, "Hello from memory-mapped file!");
    

    if (msync(mapped, FILE_SIZE, MS_SYNC) == -1) {
        perror("Failed to sync memory");
    }
    
    munmap(mapped, FILE_SIZE);
    close(fd);
    
    printf("Created memory-mapped file: %s\n", filename);
    return 0;
}

int read_memory_file(const char* filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open file");
        return -1;
    }
    
    SharedMemory* mapped = mmap(NULL, FILE_SIZE, PROT_READ, MAP_PRIVATE, fd, 0);
    if (mapped == MAP_FAILED) {
        perror("Failed to map memory");
        close(fd);
        return -1;
    }
    

    if (mapped->magic == MAGIC_NUMBER) {
        printf("Magic verified! File contents: %s\n", mapped->data);
    } else {
        printf("Warning: Magic number mismatch\n");
    }
    
    munmap(mapped, FILE_SIZE);
    close(fd);
    return 0;
}

int write_to_memory(const char* filename, const char* message, int offset) {
    int fd = open(filename, O_RDWR);
    if (fd == -1) {
        perror("Failed to open file");
        return -1;
    }
    
    SharedMemory* mapped = mmap(NULL, FILE_SIZE, PROT_READ | PROT_WRITE, 
                                MAP_SHARED, fd, 0);
    if (mapped == MAP_FAILED) {
        perror("Failed to map memory");
        close(fd);
        return -1;
    }
    

    int max_offset = sizeof(mapped->data) - strlen(message) - 1;
    if (offset < 0 || offset > max_offset) {
        offset = 0;
    }
    
    strcpy(mapped->data + offset, message);
    
    // Sync changes
    if (msync(mapped, FILE_SIZE, MS_SYNC) == -1) {
        perror("Failed to sync changes");
    }
    
    printf("Wrote '%s' at offset %d\n", message, offset);
    
    munmap(mapped, FILE_SIZE);
    close(fd);
    return 0;
}

void demonstrate_memory_mapping() {
    const char* filename = "/data/shared_memory.dat";
    
    printf("=== memory mapping for files ===\n");
    

    if (create_memory_file(filename) != 0) {
        return;
    }

    read_memory_file(filename);
    
    write_to_memory(filename, "Updated through memory mapping!", 0);
    
    read_memory_file(filename);
    
}

int main() {
    demonstrate_memory_mapping();
    return 0;
}