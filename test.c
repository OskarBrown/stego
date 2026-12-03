#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define STB_IMAGE_IMPLEMENTATION
#define OUTPUT_KANALER 4 // Vi sætter værdien til "4" fordi vi gerne vil have RGB + alpha per pixel, Dvs. antal elementer i arrayet er: Bredde * Højde * 4 
#define BITS_PER_BYTE 8








void stego_embed(size_t antal_elementer_besked ,char* besked) {
    //int antal_runder = antal_elementer_besked *
    int tælleindeks = 0;
    int bit_indeks = 0;
    for (int i = 0; i < antal_elementer_besked; i++) {
        
        for (int bit = 0; bit < BITS_PER_BYTE; bit++) {
            printf("bit%d, bit nr %d\n", bit, bit_indeks);
            

            printf("rød pixel%d\n", tælleindeks);
            tælleindeks += 4; 
            
        }
        bit_indeks++;
    
               
    
    }

   
}



int main (void) {
    
    char besked[] = "Hello World";
    size_t antal_elementer_besked = sizeof(besked) / sizeof(char);

    stego_embed(antal_elementer_besked ,besked);




    return 0;
}