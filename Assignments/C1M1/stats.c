/******************************************************************************
 * Copyright (C) 2017 by Alex Fosdick - University of Colorado
 *
 * Redistribution, modification or use of this software in source or binary
 * forms is permitted as long as the files maintain this copyright. Users are 
 * permitted to modify this and use it to learn about the field of embedded
 * software. Alex Fosdick and the University of Colorado are not liable for any
 * misuse of this material. 
 *
 *****************************************************************************/
/** @file stats.c Module 1 assignment for Nhung_2026.1. */
#include <stdint.h>
#include <stdio.h>
#include "stats.h"

int main(void)
{
    unsigned char data[] = {
         34, 201, 190, 154,   8, 194,   2,   6,
        114,  88,  45,  76, 123,  87,  25,  23,
        200, 122, 150,  90,  92,  87, 177, 244,
        201,   6,  12,  60,   8,   2,   5,  67,
          7,  87, 250, 230,  99,   3, 100,  90
    };
    const unsigned int count = sizeof data / sizeof data[0];

    puts("Assignment 1 | Phan Tran Thanh Tung | Nhung_2026.1");
    printf("Original array (%u values)\n", count);
    print_array(data, count);
    sort_array(data, count);
    puts("\nSorted array (largest to smallest)");
    print_array(data, count);
    puts("\nStatistics");
    print_statistics(find_minimum(data, count), find_maximum(data, count),
                     find_mean(data, count), find_median(data, count));
    return 0;
}

void print_array(const unsigned char *data, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i) {
        printf("%3u%c", (unsigned int)data[i],
               (i % 8 == 7 || i + 1 == count) ? '\n' : ' ');
    }
}

void sort_array(unsigned char *data, unsigned int count)
{
    for (unsigned int i = 1; i < count; ++i) {
        unsigned char value = data[i];
        unsigned int j = i;
        while (j > 0 && data[j - 1] < value) {
            data[j] = data[j - 1];
            --j;
        }
        data[j] = value;
    }
}

unsigned char find_minimum(const unsigned char *data, unsigned int count)
{
    unsigned char minimum = data[0];
    for (unsigned int i = 1; i < count; ++i) {
        if (data[i] < minimum) minimum = data[i];
    }
    return minimum;
}

unsigned char find_maximum(const unsigned char *data, unsigned int count)
{
    unsigned char maximum = data[0];
    for (unsigned int i = 1; i < count; ++i) {
        if (data[i] > maximum) maximum = data[i];
    }
    return maximum;
}

unsigned char find_mean(const unsigned char *data, unsigned int count)
{
    uint64_t sum = 0;
    for (unsigned int i = 0; i < count; ++i) sum += data[i];
    return (unsigned char)(sum / count);
}

unsigned char find_median(const unsigned char *sorted, unsigned int count)
{
    unsigned int left = (count - 1) / 2;
    unsigned int right = count / 2;
    return (unsigned char)(((unsigned int)sorted[left] + sorted[right]) / 2);
}

void print_statistics(unsigned char minimum, unsigned char maximum,
                      unsigned char mean, unsigned char median)
{
    printf("Minimum = %u\nMaximum = %u\nMean    = %u\nMedian  = %u\n",
           (unsigned int)minimum, (unsigned int)maximum,
           (unsigned int)mean, (unsigned int)median);
}
