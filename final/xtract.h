#ifndef XTRACT_H
#define XTRACT_H

int stego_extract(unsigned char* billede, char* besked_extract, int max_besked_laengde);

void embed(unsigned char* billede, const char* besked, int x, int y, int bredde, int byte_indeks, int bit);

void extract(unsigned char* billede, unsigned char* besked_extract, int byte_indeks, int x, int y, int bredde, int i, int bit);

#endif
