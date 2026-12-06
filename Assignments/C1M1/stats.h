/** @file stats.h Statistics for arrays of unsigned bytes. */
#ifndef STATS_H
#define STATS_H

/* Pass a nonempty array with count elements to each statistics function. */

/** Return the smallest element. */
unsigned char find_minimum(const unsigned char *data, unsigned int count);
/** Return the largest element. */
unsigned char find_maximum(const unsigned char *data, unsigned int count);
/** Return the arithmetic mean rounded down. */
unsigned char find_mean(const unsigned char *data, unsigned int count);
/** Return the median of a sorted array (ascending or descending), rounded down. */
unsigned char find_median(const unsigned char *sorted, unsigned int count);
/** Sort count elements in place, largest first. */
void sort_array(unsigned char *data, unsigned int count);
/** Print count elements in rows of eight. */
void print_array(const unsigned char *data, unsigned int count);
/** Print the four statistics with their labels. */
void print_statistics(unsigned char minimum, unsigned char maximum,
                      unsigned char mean, unsigned char median);
#endif
