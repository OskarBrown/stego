#include <stdio.h>




/*
int stego_extract(unsigned char* billede, char* besked_extract, int max_besked_laengde) {
    int tælleindeks_2 = 0;
    int resultat = 0;
    for (size_t i = 0; i < max_besked_laengde; i++) {
        unsigned char tegn = 0;

    // 1. Saml 8 bits fra billedet
        for (int bit = 0; bit < BITS_PER_BYTE; bit++) {
            unsigned char aflæst_bit = billede[tælleindeks_2] & 1; // tager sidste bit og skriver til aflæst_bit
            tegn |= (aflæst_bit << bit); // tager aflæst_bit og sætter og i tegn, på den måde bygger den tegn op
            tælleindeks_2 += 4;
        }

        besked_extract[i] = tegn;

        if (tegn == '\0') {
            resultat = 1; 
            break;
             
        }
    }
    return resultat;

}

void embed(unsigned char* billede, const char* besked, int x, int y, int bredde, int byte_indeks, int bit) {
    
    size_t pixel_indeks = y * bredde + x; // Regner pixels, indeks i det decoded billede
    size_t pixel_indeks_kanal = (pixel_indeks * 4) + bit_indeks % 3;
    

    unsigned char nuværende_bit = (besked[byte_indeks] >> bit) & 1; // henter bit nr fra beskeden og gemmer i ny variabel
    billede[pixel_indeks_kanal] = (billede[pixel_indeks_kanal] & ~1) | nuværende_bit; // nulstiller sidste bit i farvekanalen og sætter den til "nuværende bit" værdi                           
   
}

*/

void extract(unsigned char* billede, unsigned char* besked_extract, int x, int y, int bredde, int byte_indeks, int bit) {

    size_t pixel_indeks = y * bredde + x; // Regner pixels, indeks i det decoded billede
    size_t pixel_indeks_kanal = (pixel_indeks * 4) + byte_indeks % 3;

    unsigned char aflæst_bit = billede[pixel_indeks_kanal] & 1; // tager sidste bit og skriver til aflæst_bit
    besked_extract[byte_indeks] |= (aflæst_bit << bit); 

}





