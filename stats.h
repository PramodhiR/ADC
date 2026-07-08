
#ifndef ADC_PROJECT_STATS_H
#define ADC_PROJECT_STATS_H

#include <stdint.h>
#include "adc.h"

struct ChannelStats
{
    double mean;
    double minimum;
    double maximum;
    double standard_deviation;

    uint32_t overvoltage_count;
    uint32_t undervoltage_count;
    uint32_t sensor_fault_count;
};

void calculateStatistics(struct ADCSample *samples,
                         uint32_t record_count,
                         struct ChannelStats *results);

void detectFaults(struct ADCSample *samples,
                  uint32_t record_count,
                  struct ChannelStats *results);

uint32_t checkIntegrity(struct ADCSample *samples,
                        uint32_t record_count);

#endif