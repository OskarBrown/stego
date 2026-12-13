#include <openssl/evp.h>  
#include <limits.h>       
#include <stddef.h>       
#include <dekrypter_besked.h>



/*
Dekryptere en xtractede besked, igen en masse openssl boilerplate kode 
*/


int dekrypter_besked(char message_encrypted[], char message_decrypted[],
                     unsigned char aes_noegle[32], unsigned char tag[16],
                     size_t besked_elementer) {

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
          && EVP_DecryptInit_ex2(ctx, EVP_aes_256_gcm(),
                                 aes_noegle, gcm_iv, NULL) == 1
          && EVP_DecryptUpdate(ctx, (unsigned char *)message_decrypted,
                               &skrevet, (const unsigned char *)message_encrypted,
                               (int)besked_elementer) == 1
          && EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_TAG, 16, tag) == 1
          && EVP_DecryptFinal_ex(ctx, slutbuffer, &slutlaengde) == 1;

    EVP_CIPHER_CTX_free(ctx);
    return ok;
}