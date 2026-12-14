#include <openssl/evp.h>
#include <openssl/pem.h>
#include <stdio.h>

/*
Beregner den delte hemmelighed og returnerer den delte hemmelighed
*/

int beregn_delt_hemmelighed(EVP_PKEY *privat, EVP_PKEY *modpart_offentlig, unsigned char delte_hemmelighed[32]) {
    
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(privat, NULL);
    
    if (ctx == NULL) {
        return 0;
    }

    size_t laengde = 32;
    int ok = EVP_PKEY_derive_init(ctx) == 1
          && EVP_PKEY_derive_set_peer(ctx, modpart_offentlig) == 1
          && EVP_PKEY_derive(ctx, delte_hemmelighed, &laengde) == 1;

    EVP_PKEY_CTX_free(ctx);
    return ok;
}


/*

Test funktion til at teste om funktionen virker som den skal

int main(void)
{
    const char alice_pub_pem[] =
        "-----BEGIN PUBLIC KEY-----\n"
        "MCowBQYDK2VuAyEAW4d/lMUQh0+jMvzdSFRYcRodr9FhO+G7ZCb4Qk8towk=\n"
        "-----END PUBLIC KEY-----\n";

    const char bob_priv_pem[] =
        "-----BEGIN PRIVATE KEY-----\n"
        "MC4CAQAwBQYDK2VuBCIEILi6v0yEnjmNiveUZ4Yl8VlXzdTzDPsPl5ib8L7ytIpN\n"
        "-----END PRIVATE KEY-----\n";

    BIO *alice_bio = BIO_new_mem_buf(alice_pub_pem, -1);
    BIO *bob_bio = BIO_new_mem_buf(bob_priv_pem, -1);

    EVP_PKEY *alice_pub = alice_bio
        ? PEM_read_bio_PUBKEY(alice_bio, NULL, NULL, NULL)
        : NULL;
    EVP_PKEY *bob_priv = bob_bio
        ? PEM_read_bio_PrivateKey(bob_bio, NULL, NULL, NULL)
        : NULL;

    BIO_free(alice_bio);
    BIO_free(bob_bio);

    unsigned char delt_hemmelighed[32];
    int ok = alice_pub && bob_priv
          && beregn_delt_hemmelighed(bob_priv, alice_pub, delt_hemmelighed);

    EVP_PKEY_free(alice_pub);
    EVP_PKEY_free(bob_priv);

    if (!ok) {
        fprintf(stderr, "Kunne ikke beregne den delte hemmelighed.\n");
        return 1;
    }

    for (size_t i = 0; i < sizeof delt_hemmelighed; i++) {
        printf("%02x", (unsigned int)delt_hemmelighed[i]);
    }
    putchar('\n');

    return 0;
}
*/