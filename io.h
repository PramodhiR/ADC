#ifndef IO_H
#define IO_H

#include "adc.h"

int loadBinaryFile(const char *filename,
                   struct ADCSample **samples,
                   struct FileHeader *header);

#endif