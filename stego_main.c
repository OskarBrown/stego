#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define OUTPUT_KANALER 4 // Vi sætter værdien til "4" fordi vi gerne vil have RGB + alpha per pixel, Dvs. antal elementer i arrayet er: Bredde * Højde * 4 
#define BITS_PER_BYTE 8




void stego_embed(unsigned char* billede, size_t antal_elementer, size_t antal_elementer_besked ,const char* besked) {
    //int antal_runder = antal_elementer_besked *
    int tælleindeks = 0;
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




int main(void) {
    const char filnavn[] = "billede_test.png";
    const char besked[] = "Hello World";
    int bredde;
    int hoejde;
    int n;

    int valg = 0; // 1 = embedding, ellers extraction
    unsigned char *billede = NULL;

    if (valg == 1) {
        billede = stbi_load(filnavn, &bredde, &hoejde, &n, OUTPUT_KANALER); // Udfylder parameterne i funktionen kræver (læses under usage i stb_image.h)

        if (billede == NULL) {
            exit(EXIT_FAILURE);
        }

        size_t antal_elementer = bredde * hoejde * OUTPUT_KANALER;
        size_t antal_elementer_besked = strlen(besked) + 1;



        stego_embed(billede, antal_elementer, antal_elementer_besked ,besked);
        
        int resultat = stbi_write_png("output.png", bredde, hoejde, OUTPUT_KANALER, billede, bredde * OUTPUT_KANALER);


        if (resultat == 1) {
            printf("Embedding lykkedes!");
        } else {
            printf("Embedding fejlede!");
        }
    } else {
        billede = stbi_load("output.png", &bredde, &hoejde, &n, OUTPUT_KANALER);

        

        size_t antal_elementer = bredde * hoejde * OUTPUT_KANALER;
        size_t max_besked_laengde = (antal_elementer / 4) / 8; // maks er 1 bit pr pixel

        char* besked_extract = calloc(max_besked_laengde + 1, sizeof(char)); // calloc så buffer er fyldt med '\0'

        if (billede == NULL || besked_extract == NULL) {
            exit(EXIT_FAILURE);
        }

        int resultat_extract = stego_extract(billede, besked_extract, max_besked_laengde);

        if (resultat_extract == 1) {
            int besked_indeks = 0;
            while (besked[besked_indeks] != '\0') {
                printf("%c", besked[besked_indeks]);
                besked_indeks++;
            } 
            printf("\n");
        } else {
            printf("Extraction fejldede\n");
        }






    }

    return 0;




}   


