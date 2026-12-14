#ifndef STEGO_MAIN_V2_H
#define STEGO_MAIN_V2_H

#include <stddef.h>

void stego_embed(unsigned char* billede, size_t antal_elementer, size_t antal_elementer_besked ,const char* besked);

int stego_extract(unsigned char* billede, char* besked_extract, int max_besked_laengde);

#endif
