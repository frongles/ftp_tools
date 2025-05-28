#ifndef LOG_H
#define LOG_H

#include <stdio.h>


#ifndef LOG_TAG
#error undefined log tag
#endif
int verbose = 0;

#define LOG(msg, ...) \
    do { \
        if (verbose) fprintf(stderr, LOG_TAG msg "\n", ##__VA_ARGS__); \
    } while (0)


#endif