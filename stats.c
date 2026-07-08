//
// Created by my pc on 08/07/2026.
//
# include "stats.h"
# include <math.h>
#include <stdint.h>

#include "adc.h"

double sum_square;

void calulateStatistics( struct ADCSample *samples,uint32_t record_count,struct ChannelStats *results )
{
    for (int channel =0; channel<4; channel++)
        {
        double sum =0.0;
        double sum_swure=0.0;
        uint32_t count=0;

        results[channel].minimum = 999.0;
        results[channel].maximum = 0;


    for (uint32_t i=0; i<record_count; i++) {
        struct ADCSample *current = samples;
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
            results[channel].mean = 0;
            results[channel].standard_deviation = 0;
        }
        }
}
