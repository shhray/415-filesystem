#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "fsLow.h"

static FILE *volFile = NULL;
static uint64_t g_blockSize = 0;

// simple helper used by your driver or mkfs wrapper
// call this before LBAread/LBAwrite
int startVolume(const char *filename, uint64_t blockSize) {
    g_blockSize = blockSize;
    volFile = fopen(filename, "r+b");
    if (!volFile) {
        volFile = fopen(filename, "w+b");
        if (!volFile) return -1;
    }
    return 0;
}

int64_t LBAread(void *buffer, uint64_t lbaCount, uint64_t lbaPosition) {
    if (!volFile || g_blockSize == 0) return 0;
    if (fseeko(volFile, (off_t)(lbaPosition * g_blockSize), SEEK_SET) != 0)
        return 0;
    size_t n = fread(buffer, g_blockSize, lbaCount, volFile);
    return (int64_t)n;
}

int64_t LBAwrite(void *buffer, uint64_t lbaCount, uint64_t lbaPosition) {
    if (!volFile || g_blockSize == 0) return 0;
    if (fseeko(volFile, (off_t)(lbaPosition * g_blockSize), SEEK_SET) != 0)
        return 0;
    size_t n = fwrite(buffer, g_blockSize, lbaCount, volFile);
    fflush(volFile);
    return (int64_t)n;
}
