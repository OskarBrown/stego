#ifndef TILFAELDIGHED_GENERATOR_OG_KOORDINAT_H
#define TILFAELDIGHED_GENERATOR_OG_KOORDINAT_H
#include <stdint.h>

void tilfaeldighed_generator_og_koordinat(
    int bredde, int hoejde, const unsigned char seed[],
    uint64_t i, int *x, int *y);

#endif
