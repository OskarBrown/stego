#ifndef KRYPTER_BESKED_H
#define KRYPTER_BESKED_H

#include <stddef.h>

int krypter_besked(char message[], char message_encrypted[],unsigned char aes_noegle[32], unsigned char tag[16], size_t besked_elementer);

#endif
