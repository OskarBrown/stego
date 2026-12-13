#ifndef DELT_HEMMELIGHED_H
#define DELT_HEMMELIGHED_H

#include <openssl/types.h>

int beregn_delt_hemmelighed(EVP_PKEY *privat, EVP_PKEY *modpart_offentlig, unsigned char delte_hemmelighed[32]);

#endif
