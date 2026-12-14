#include <string.h>
#include <openssl/evp.h>
#include <openssl/kdf.h>
#include "udled_noegler.h"

/*
Udleder de to nøgler AES og Seed, indeholder meget openssl boilerplate kode.
*/

int udled_noegler(const unsigned char delt_hemmelighed[32], unsigned char aes_noegle[32], unsigned char pixel_seed[32]) {
    const char *info[] = {"message-key", "pixel-seed"}; // Array af pointere
    unsigned char *output[] = {aes_noegle, pixel_seed}; // Array af pointere

    for (int i = 0; i < 2; i++) {
        EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_HKDF, NULL);
        if (ctx == NULL) {
            return 0;
        }

        size_t laengde = 32;
        int ok = EVP_PKEY_derive_init(ctx) == 1
              && EVP_PKEY_CTX_set_hkdf_md(ctx, EVP_sha256()) == 1
              && EVP_PKEY_CTX_set1_hkdf_key(ctx, delt_hemmelighed, 32) == 1
              && EVP_PKEY_CTX_add1_hkdf_info(
                     ctx, (const unsigned char *)info[i], (int)strlen(info[i])) == 1
              && EVP_PKEY_derive(ctx, output[i], &laengde) == 1;

        EVP_PKEY_CTX_free(ctx);

        if (!ok) {
            return 0;
        }
    }

    return 1;
}