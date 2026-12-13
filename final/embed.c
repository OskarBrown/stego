#include <stdio.h>
#include <stdlib.h>


#define OUTPUT_KANALER 4 // Vi sætter værdien til "4" fordi vi gerne vil have RGB + alpha per pixel, Dvs. antal elementer i arrayet er: Bredde * Højde * 4 
#define BITS_PER_BYTE 8





/*
void stego_embed(unsigned char* billede, size_t antal_elementer_besked, const char* besked, int x, int y) {
    //int antal_runder = antal_elementer_besked *
    int tælleindeks = 0; // 0 fordi rød er første farve
    int bit_indeks = 0;
    for (int i = 0; i < antal_elementer_besked; i++) {
        
        for (int bit = 0; bit < BITS_PER_BYTE; bit++) {

            unsigned char nuværende_bit = (besked[bit_indeks] >> bit) & 1; // henter bit nr fra beskeden og gemmer i ny variabel
            billede[tælleindeks] = (billede[tælleindeks] & ~1) | nuværende_bit; // nulstiller sidste bit i den røde farvekanal og sætter den til "nuværende bit" værdi


            tælleindeks += 4; 
            
        }
        bit_indeks++;
    
               
    
    }
   
}

*/

void embed(unsigned char* billede, const char* besked, int x, int y, int bredde, int byte_indeks, int bit) {
    
    size_t pixel_indeks = y * bredde + x; // Regner pixels, indeks i det decoded billede
    size_t pixel_indeks_kanal = (pixel_indeks * 4) + byte_indeks % 3;
    

    unsigned char nuværende_bit = (besked[byte_indeks] >> bit) & 1; // henter bit nr fra beskeden og gemmer i ny variabel
    billede[pixel_indeks_kanal] = (billede[pixel_indeks_kanal] & ~1) | nuværende_bit; // nulstiller sidste bit i farvekanalen og sætter den til "nuværende bit" værdi                           
   
}



int main(void) {

}

