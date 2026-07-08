#ifndef ADC_H
#define ADC_H
#include "adc.h"
#include <stdint.h>


struct FileHeader
{
    uint32_t magic;
    uint16_t version;
    uint16_t channel_count;
    uint32_t record_count;
    uint32_t sample_rate_hz;
    uint8_t reserved[8];
};


struct ADCSample
{
    float timestamp;
    uint8_t channel_id;
    uint16_t raw_value;
    float voltage;
    int16_t temperature;
    uint8_t status_flags;
    uint32_t sequence_number;
};


void calculateVoltages(struct ADCSample *samples,
                       uint32_t record_count);


#endif