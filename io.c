#include "io.h"
#include <stdio.h>
#include <stdlib.h>

int loadBinaryFile(const char *filename,
                   struct ADCSample **samples,
                   struct FileHeader *header)
{
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL)
        return 0;


    fread(header, sizeof(struct FileHeader), 1, fp);


    if (header->magic != 0xADC1BEEF)
    {
        fclose(fp);
        return 0;
    }


    *samples = malloc(header->record_count *
                      sizeof(struct ADCSample));


    if (*samples == NULL)
    {
        fclose(fp);
        return 0;
    }


    for (uint32_t i = 0; i < header->record_count; i++)
    {
        fread(&(*samples)[i].timestamp,
              sizeof(float), 1, fp);

        fread(&(*samples)[i].channel_id,
              sizeof(uint8_t), 1, fp);

        fread(&(*samples)[i].raw_value,
              sizeof(uint16_t), 1, fp);

        fread(&(*samples)[i].temperature,
              sizeof(int16_t), 1, fp);

        fread(&(*samples)[i].status_flags,
              sizeof(uint8_t), 1, fp);

        fread(&(*samples)[i].sequence_number,
              sizeof(uint32_t), 1, fp);

        fseek(fp, 2, SEEK_CUR);
    }


    fclose(fp);

    return 1;
}
