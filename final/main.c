#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#include <openssl/hmac.h>
#include <openssl/evp.h>  // EVP_sha256() 
#include <openssl/pem.h>

#include "dekrypter_besked.h"
#include "delt_hemmelighed.h"
#include "embed.h"
#include "krypter_besked.h"
#include "pixel_tjek.h"
#include "stego_main_v2.h"
#include "tilfaeldighed_generator_og_koordinat.h"
#include "udled_noegler.h"
#include "xtract.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define OUTPUT_KANALER 4 // Vi sætter værdien til "4" fordi vi gerne vil have RGB + alpha per pixel, Dvs. antal elementer i arrayet er: Bredde * Højde * 4 
#define BITS_PER_BYTE 8

/*
 * Payload-struktur: [Beskedlængde][Tag][Ciphertext]
 *
 * Byte 0-3:   Længden af den krypterede besked (big-endian).
 * Byte 4-19:  AES-GCM autentificeringstag.
 * Byte 20+:   Den krypterede besked.
 *
 */



int main(int argc, char* argv[]) {
    int opt;
    int valg; // 1 = embedding, ellers extraction
    char* output_filnavn = NULL;
    char* input_filnavn = NULL;
    char* message = NULL;
    EVP_PKEY* public_key = NULL;
    EVP_PKEY* secret_key = NULL;
    unsigned char delt_hemmelighed[32];
    int x, y;



    int bredde;
    int hoejde;
    int n;

    unsigned char *billede = NULL;

    while ((opt = getopt(argc, argv, "exi:o:p:s:m:h")) != -1) { // -e -x -h er "kontakter" -i -o -m kræver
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
            case 'p':
                printf("Public_key %s\n", optarg);
                FILE *public = fopen(optarg, "r");
                if (public == NULL) {
                    printf("Public key couldnt load\n");
                    exit(EXIT_FAILURE);
                }
                public_key = PEM_read_PUBKEY(public, NULL, NULL, NULL);
                fclose(public);
                break;
            case 's':
                printf("Secret_key %s\n", optarg);
                FILE *secret = fopen(optarg, "r");
                if (secret == NULL) {
                    printf("Secret key couldnt load\n");
                    exit(EXIT_FAILURE);
                }
                secret_key = PEM_read_PrivateKey(secret, NULL, NULL, NULL);
                fclose(secret);
                break;
            case 'h':
                printf(
                    "\n=== LSB Steganography Tool ===\n\n"
                    "Operations:\n"
                    "  -e    Embed message\n"
                    "  -x    Extract message\n"
                    "  -h    Display help\n\n"
                    "Arguments:\n"
                    "  -i    Input PNG image\n"
                    "  -o    Output PNG image\n"
                    "  -m    Text message\n"
                    "  -p    Other user's public key (.pem)\n"
                    "  -s    Your private key (.pem)\n\n"
                );
                return EXIT_SUCCESS;

            default:
                printf("None of the provided arguments are valid use -h for help!\n");
                return 1;               
        }
    }
    
    billede = stbi_load(input_filnavn, &bredde, &hoejde, &n, OUTPUT_KANALER);
    if (billede == NULL) {
        printf("PNG failed to load\n");
        exit(EXIT_FAILURE);
    }
        
        // Beregn den delte hemmelighed
    int beregn_delt_hemmelighed_resultat = beregn_delt_hemmelighed(secret_key, public_key, delt_hemmelighed);
    if (beregn_delt_hemmelighed_resultat == 0) {
        printf("Falied to calculate shared secret\n");
        exit(EXIT_FAILURE);
    }
    EVP_PKEY_free(secret_key);
    EVP_PKEY_free(public_key);
        // Udled nøglerne
    unsigned char aes_noegle[32];
    unsigned char pixel_seed[32];

    int udled_noegler_resultat = udled_noegler(delt_hemmelighed, aes_noegle, pixel_seed);
    if (udled_noegler_resultat == 0) {
        printf("Calculating shared secret failed\n");
        exit(EXIT_FAILURE);
    }
    unsigned char* brugte = calloc(bredde * hoejde, sizeof(unsigned char));
    uint64_t taeller = 0;
    unsigned char tag[16];
    
    if (valg == 1) {

        // Krypter beskeden
        size_t besked_elementer = strlen(message) + 1;

        if ((size_t)bredde * hoejde / 8 < besked_elementer + 20) {
            printf("Message too large for image\n");
            exit(EXIT_FAILURE);
        }

        char* message_encrypted = calloc(besked_elementer, sizeof(char));

        if (message_encrypted == NULL) {
            exit(EXIT_FAILURE);
        }

        int krypter_besked_resultat = krypter_besked(
            message, message_encrypted, aes_noegle, tag, besked_elementer);

        if (krypter_besked_resultat == 0) {
            printf("Failed to encrypt message\n");
            exit(EXIT_FAILURE);
        }

        // Alloker plads til header og krypteret besked
        size_t payload_elementer = besked_elementer + 20;
        unsigned char* payload = calloc(payload_elementer, sizeof(unsigned char));

        if (payload == NULL) {
            exit(EXIT_FAILURE);
        }

        // Gem beskedens længde i de første 4 bytes (big-endian)
        payload[0] = (besked_elementer >> 24) & 0xFF;
        payload[1] = (besked_elementer >> 16) & 0xFF;
        payload[2] = (besked_elementer >> 8) & 0xFF;
        payload[3] = besked_elementer & 0xFF;

        // Gem tag og krypteret besked
        memcpy(payload + 4, tag, 16);
        memcpy(payload + 20, message_encrypted, besked_elementer);

        // Embedding
        for (size_t i = 0; i < payload_elementer * 8; i++) {

            do {
                tilfaeldighed_generator_og_koordinat(
                    bredde, hoejde, pixel_seed, taeller, &x, &y);
                taeller++;

            } while (pixel_tjek(x, y, bredde, brugte));
            printf("Embed: x = %d, y = %d\n", x, y);
            embed(billede, (const char*)payload, x, y, bredde, i / 8, i % 8);
        }

        // Encode billedet og free
        int resultat = stbi_write_png(output_filnavn, bredde, hoejde,
                                    OUTPUT_KANALER, billede,
                                    bredde * OUTPUT_KANALER);

        stbi_image_free(billede);
        free(brugte);
        free(message_encrypted);
        free(payload);

        if (resultat == 1) {
            printf("Embedding successful!\n");
        } else {
            printf("Embedding failed!\n");
        }
    } else {

        // Alloker plads til den samlede besked inklusiv header
        size_t maks_elementer = (size_t)bredde * hoejde / 8;

        if (maks_elementer < 20) {
            printf("Image too small\n");
            exit(EXIT_FAILURE);
        }

        unsigned char* besked_extract = calloc(maks_elementer, sizeof(unsigned char));

        if (besked_extract == NULL) {
            exit(EXIT_FAILURE);
        }

        // Extract headeren
        for (size_t i = 0; i < 20 * 8; i++) {

            do {
                tilfaeldighed_generator_og_koordinat(
                    bredde, hoejde, pixel_seed, taeller, &x, &y);
                taeller++;

            } while (pixel_tjek(x, y, bredde, brugte));
            printf("extract headeren: x = %d, y = %d\n", x, y);
            extract(billede, besked_extract, x, y, bredde, i / 8, i % 8);
        }

        // Aflæs beskedens længde fra de første 4 bytes
        size_t besked_elementer = ((uint32_t)besked_extract[0] << 24)
                                | ((uint32_t)besked_extract[1] << 16)
                                | ((uint32_t)besked_extract[2] << 8)
                                |  (uint32_t)besked_extract[3];

        // Kopier taggen fra headeren
        memcpy(tag, besked_extract + 4, 16);

        if (besked_elementer == 0 || besked_elementer > maks_elementer - 20) {
            printf("Invalid message length\n");
            exit(EXIT_FAILURE);
        }

        // Extract den krypterede besked
        for (size_t i = 20 * 8; i < (besked_elementer + 20) * 8; i++) {

            do {
                tilfaeldighed_generator_og_koordinat(
                    bredde, hoejde, pixel_seed, taeller, &x, &y);
                taeller++;

            } while (pixel_tjek(x, y, bredde, brugte));
            printf("extract: x = %d, y = %d\n", x, y);
            extract(billede, besked_extract, x, y, bredde, i / 8, i % 8);
        }

        // Dekrypter beskeden
        char* message_decrypted = calloc(besked_elementer + 1, sizeof(char));

        if (message_decrypted == NULL) {
            exit(EXIT_FAILURE);
        }

        int dekrypter_besked_resultat = dekrypter_besked(
            (char*)besked_extract + 20, message_decrypted,
            aes_noegle, tag, besked_elementer);

        if (dekrypter_besked_resultat == 1) {
            printf("Message: %s\n", message_decrypted);
        } else {
            printf("Decryption failed\n");
        }

        stbi_image_free(billede);
        free(brugte);
        free(besked_extract);
        free(message_decrypted);
    }

    return 0;
}   