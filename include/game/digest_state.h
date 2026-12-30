#ifndef GAME_DIGEST_STATE_H_
#define GAME_DIGEST_STATE_H_

typedef struct Sha1Ctx {
    unsigned int h[5];
    unsigned int countLo, countHi;
    int unk1c;
    unsigned char buf[64];
    int unk60, unk64;
} Sha1Ctx;

extern void func_0204f318(unsigned char *output, const unsigned char *data, int size,
    const unsigned char *key, int keySize);

#endif
