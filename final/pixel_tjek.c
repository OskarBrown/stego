#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>


/*
Kræver et calloced "brugte" array med det samme antal elementer som der er pixels i billedet. 
Alle elementer starter på 0 hvilke betyder at der indeks ikke er brugt til embedding/extraction,
Funktionen returnerer "false" hvis position/indeks ikke er brugt
*/

bool pixel_tjek(int x, int y, int bredde, unsigned char* brugte) {

    size_t pixel_indeks = y * bredde + x; // Regner pixels, indeks i det decoded billede

    if (brugte[pixel_indeks] == 0) {
        brugte[pixel_indeks] = 1;
        return false;
    } else {
        return true;
    }

}
