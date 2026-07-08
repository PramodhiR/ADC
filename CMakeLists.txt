cmake_minimum_required(VERSION 4.1)
project(ADC C)

set(CMAKE_C_STANDARD 99)

add_executable(ADC main.c
        io.h
        stats.h
        io.c
        adc.c
        stats.c
        adc.h)
