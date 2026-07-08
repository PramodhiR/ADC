
#include "stats.h"
#include <math.h>
#include <stdint.h>

#include "adc.h"


void calculateStatistics(struct ADCSample *samples,
                         uint32_t record_count,
                         struct ChannelStats *results)
{
    for (int channel = 0; channel < 4; channel++)
    {
        double sum = 0.0;
        double sum_square = 0.0;
        uint32_t count = 0;

        results[channel].minimum = 999.0;
        results[channel].maximum = 0.0;

        for (uint32_t i = 0; i < record_count; i++)
        {
            struct ADCSample *current = samples + i;

            if (current->channel_id == channel)
            {
                double voltage = current->voltage;

                sum += voltage;
                sum_square += voltage * voltage;
                count++;

                if (voltage < results[channel].minimum)
                {
                    results[channel].minimum = voltage;
                }

                if (voltage > results[channel].maximum)
                {
                    results[channel].maximum = voltage;
                }
            }
        }

        if (count > 0)
        {
            results[channel].mean = sum / count;

            results[channel].standard_deviation =
                    sqrt((sum_square / count) -
                         (results[channel].mean *
                          results[channel].mean));
        }
        else
        {
            results[channel].mean = 0.0;
            results[channel].standard_deviation = 0.0;
        }
    }
}


void detectFaults(struct ADCSample *samples,
                  uint32_t record_count,
                  struct ChannelStats *results)
{
    for (int i = 0; i < 4; i++)
    {
        results[i].overvoltage_count = 0;
        results[i].undervoltage_count = 0;
        results[i].sensor_fault_count = 0;
    }

    for (uint32_t i = 0; i < record_count; i++)
    {
        struct ADCSample *current = samples + i;

        if (current->voltage > 3.0)
        {
            results[current->channel_id].overvoltage_count++;
        }

        if (current->voltage < 0.3)
        {
            results[current->channel_id].undervoltage_count++;
        }

        if (current->status_flags & 0x01)
        {
            results[current->channel_id].sensor_fault_count++;
        }
    }
}


uint32_t checkIntegrity(struct ADCSample *samples,
                        uint32_t record_count)
{
    uint32_t errors = 0;

    for (uint32_t i = 1; i < record_count; i++)
    {
        struct ADCSample *previous = samples + i - 1;
        struct ADCSample *current = samples + i;

        if (current->sequence_number !=
            previous->sequence_number + 1)
        {
            errors++;
        }
    }

    return errors;
}



