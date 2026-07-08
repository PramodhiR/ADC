//
// Created by my pc on 08/07/2026.
//


#ifndef STATS_H
#define STATS_H
#include <stdint.h>

struct ChannelStats {
    double mean;
    double minimum;
    double maximum;
    double standard_deviation;


};

void calculateStatistics(struct ADCSample *samples,
                         uint32_t record_count,
                         struct ChannelStats *results);


#endif