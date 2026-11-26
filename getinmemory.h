#ifndef __getinmemory_h
#define __getinmemory_h
#include <stdint.h>
#include <curl/curl.h>

struct MemoryStruct {
    char *memory;
    size_t size;
};

int getinmemory_init(void);
int getinmemory_exit(void);
int getinmemory(const char * url,struct MemoryStruct * chunk);

#endif
