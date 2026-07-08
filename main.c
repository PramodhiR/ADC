
#include <stdio.h>
#include <stdlib.h>

#include "adc.h"
#include "io.h"
#include "stats.h"


uint32_t checkIntegrity(struct ADCSample * samples, uint32_t uint32);

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Please provide binary file name\n");
        return 1;
    }


    struct FileHeader header;
    struct ADCSample *samples = NULL;
    struct ChannelStats results[4];


    if (!loadBinaryFile(argv[1],
                        &samples,
                        &header))
    {
        printf("Loading failed\n");
        return 1;
    }


    calculateVoltages(samples,
                      header.record_count);


    calculateStatistics(samples,
                         header.record_count,
                         results);


    detectFaults(samples,
                 header.record_count,
                 results);


    uint32_t errors =
            checkIntegrity(samples,
                           header.record_count);


    printf("Analysis complete\n");
    printf("Integrity errors: %u\n", errors);


    writeResults("results.txt",
        results,
        errors);



    free(samples);


    return 0;
}
