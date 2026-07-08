#ifndef IO_H
#define IO_H

#include "adc.h"
#include "stats.h"

int loadBinaryFile(const char *filename,
                   struct ADCSample **samples,
                   struct FileHeader *header);

void writeResults(const char *filename,struct ChannelStats *results,uint32_t intergrity_errors);
#endif