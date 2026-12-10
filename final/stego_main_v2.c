#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#include <openssl/hmac.h>
#include <openssl/evp.h>  // EVP_sha256() 

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define OUTPUT_KANALER 4 // Vi sætter værdien til "4" fordi vi gerne vil have RGB + alpha per pixel, Dvs. antal elementer i arrayet er: Bredde * Højde * 4 
#define BITS_PER_BYTE 8





void stego_embed(unsigned char* billede, size_t antal_elementer, size_t antal_elementer_besked ,const char* besked) {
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




int main(int argc, char* argv[]) {
    int opt;
    int valg; // 1 = embedding, ellers extraction
    char* output_filnavn = NULL;
    char* input_filnavn = NULL;
    char* message = NULL;
    int bredde;
    int hoejde;
    int n;

    unsigned char *billede = NULL;

    while ((opt = getopt(argc, argv, "exi:o:m:h")) != -1) { // -e -x -h er "kontakter" -i -o -m kræver
        if (opt == 'h') {

        }
        switch (opt) {
            case 'e':
                printf("Mode: Embedding\n");
                valg = 1;
                break;
            case 'x':
                printf("Mode: Extraction\n");
                valg = 0;
                break;
            case 'i':
                printf("Input: %s\n", optarg);
                input_filnavn = strdup(optarg);
                break;
            case 'o':
                printf("Output %s\n", optarg);
                output_filnavn = strdup(optarg);
                break;
            case 'm':
                printf("Message %s\n", optarg);
                message = strdup(optarg);
                break;
            case 'h':
                printf("you choose the helpmenu\n");
                break;
            default:
                printf("None of the provided arguments are valid use -h for help!\n");
                return 1;               
        }
    }

    if (valg == 1) {
        billede = stbi_load(input_filnavn, &bredde, &hoejde, &n, OUTPUT_KANALER); // Udfylder parameterne i funktionen kræver (læses under usage i stb_image.h)

        if (billede == NULL) {
            printf("PNG failed to load\n");
            exit(EXIT_FAILURE);
        }

        size_t antal_elementer = bredde * hoejde * OUTPUT_KANALER;
        size_t antal_elementer_besked = strlen(message) + 1;

        if (antal_elementer_besked > antal_elementer / OUTPUT_KANALER / BITS_PER_BYTE) {
            printf("Message is too long for this image.\n");
            exit(EXIT_FAILURE);
        }


        stego_embed(billede, antal_elementer, antal_elementer_besked ,message);
        
        int resultat = stbi_write_png(output_filnavn, bredde, hoejde, OUTPUT_KANALER, billede, bredde * OUTPUT_KANALER);


        if (resultat == 1) {
            printf("Embedding lykkedes!\n");
        } else {
            printf("Embedding fejlede!\n");
        }
    } else {
        billede = stbi_load(input_filnavn, &bredde, &hoejde, &n, OUTPUT_KANALER);

        size_t antal_elementer = bredde * hoejde * OUTPUT_KANALER;
        size_t max_besked_laengde = (antal_elementer / 4) / 8; // maks er 1 bit pr pixel

        char* besked_extract = calloc(max_besked_laengde + 1, sizeof(char)); // calloc så buffer er fyldt med '\0'

        if (billede == NULL || besked_extract == NULL) {
            exit(EXIT_FAILURE);
        }

        int resultat_extract = stego_extract(billede, besked_extract, max_besked_laengde);

        if (resultat_extract == 1) {
            int besked_indeks = 0;
            while (besked_extract[besked_indeks] != '\0') {
                printf("%c", besked_extract[besked_indeks]);
                besked_indeks++;
            } 
            printf("\n");
        } else {
            printf("Extraction fejldede\n");
        }






    }

    return 0;




}   


