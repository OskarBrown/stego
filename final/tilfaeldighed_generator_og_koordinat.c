#include <openssl/hmac.h>
#include <openssl/evp.h>  // EVP_sha256()
#include <stdio.h>
#include <stdint.h>

/*
Vi tager seedet og beregner et tilfæligt koordinatsæt, vi gør det med en hmac sha256 fordi at, 
så vi sikre på at vi får præcist samme koordinatsæt med samme seed og interation på alle maskiner.
*/

void tilfaeldighed_generator_og_koordinat(
    int bredde, int hoejde, const unsigned char seed[],
    uint64_t i, int *x, int *y)
{
    unsigned char output[32] = {0};

    HMAC(EVP_sha256(), seed, 32, (const unsigned char *)&i, sizeof i, output, NULL); // laver en hmac hash med de supplerede værdier


    uint32_t tal = ((uint32_t)output[0] << 24) // Tager de 4 færste bytes og bygger et 4bytes/32bit unsigned heltal med det 
                 | ((uint32_t)output[1] << 16)
                 | ((uint32_t)output[2] << 8)
                 |  (uint32_t)output[3];

    uint64_t antal_pixels = (uint64_t)bredde * (uint64_t)hoejde; // Ganger bredde og hoejde så vi får antal pixels i billedet
    uint64_t pixel = tal % antal_pixels; // Vi finder et gylidgt pixel indeks fra 0 til antal_pixels - 1

    *x = (int)(pixel % bredde); // Finder x koordinat
    *y = (int)(pixel / bredde); // Finder y koordinat
}

