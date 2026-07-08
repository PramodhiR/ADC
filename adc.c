//
// Created by my pc on 08/07/2026.
#include "adc.h"


void calculateVoltages(struct ADCSample *samples,
                       uint32_t record_count)
{

    for (uint32_t i = 0; i < record_count; i++)
    {

        samples[i].voltage =
                (samples[i].raw_value / 4095.0) * 3.3;

    }

}