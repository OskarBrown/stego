#include <stdio.h>
#include <openssl/evp.h>
#include <openssl/core_names.h>
#include <limits.h>
#include <string.h>


/*
https://github.com/openssl/openssl/blob/master/demos/cipher/aesgcm.c
Tager derfra, meget boilerplate kode fra openssl,
iv er hardcoded nu det ikke optimalt den skal være tilfældigt genereret for hver kryptering
*/





int krypter_besked(char message[], char message_encrypted[],unsigned char aes_noegle[32], unsigned char tag[16], size_t besked_elementer) {
    
    const unsigned char gcm_iv[12] = {
        0x99, 0xaa, 0x3e, 0x68, 0xed, 0x81,
        0x73, 0xa0, 0xee, 0xd0, 0x66, 0x84
    };
    // OpenSSL tager beskedens længde som int.
    if (besked_elementer > INT_MAX) {
        return 0;
    }

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    int skrevet;
    int slutlaengde;
    unsigned char slutbuffer[EVP_MAX_BLOCK_LENGTH];

    int ok = ctx != NULL
          && EVP_EncryptInit_ex2(ctx, EVP_aes_256_gcm(),
                                 aes_noegle, gcm_iv, NULL) == 1
          && EVP_EncryptUpdate(ctx, (unsigned char *)message_encrypted,
                               &skrevet, (const unsigned char *)message,
                               (int)besked_elementer) == 1
          && EVP_EncryptFinal_ex(ctx, slutbuffer, &slutlaengde) == 1
          && EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, 16, tag) == 1;

    EVP_CIPHER_CTX_free(ctx);
    return ok;
}

/*
Testfunktion til krypter_besked

int main(void) {
    
    char message[] = "Hello World";
    size_t besked_elementer = strlen(message) + 1;
    char *message_encrypted = malloc(besked_elementer * (sizeof(char)));
    unsigned char aes_noegle[32] = {1,2,3};
    unsigned char tag[16];

    printf("%s\n", message);

    int resultat = krypter_besked(message, message_encrypted, aes_noegle, tag, besked_elementer);

    printf("%s\n", message_encrypted);

    return 0;


}
*/



