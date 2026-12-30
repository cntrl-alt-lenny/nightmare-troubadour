#include "../game/digest_state.h"
extern int func_0204ee0c(Sha1Ctx *ctx);
extern int func_0204ec64(Sha1Ctx *ctx, const unsigned char *data, unsigned int len);
extern int func_0204ed50(Sha1Ctx *ctx, unsigned char *digest);

void func_0204e68c(unsigned char *output, const unsigned char *data, int size,
    const unsigned char *key, int keySize) {
    unsigned char inner[0x40];
    unsigned char outer[0x40];
    unsigned char storage[0x14];
    Sha1Ctx ctx;
    unsigned char *digest = storage;
    int i;

    if (output == 0) {
        return;
    }
    if (data == 0) {
        return;
    }
    if (size == 0) {
        return;
    }
    if (key == 0) {
        return;
    }
    if (keySize == 0) {
        return;
    }
    if (keySize > 0x40) {
        func_0204ee0c(&ctx);
        func_0204ec64(&ctx, key, keySize);
        func_0204ed50(&ctx, digest);
        key = digest;
        keySize = 0x14;
    }
    for (i = 0; i < keySize; i++) {
        inner[i] = *key ^ 0x36;
        outer[i] = *key++ ^ 0x5c;
    }
    for (; i < 0x40; i++) {
        inner[i] = 0x36;
        outer[i] = 0x5c;
    }
    func_0204ee0c(&ctx);
    func_0204ec64(&ctx, inner, 0x40);
    func_0204ec64(&ctx, data, size);
    func_0204ed50(&ctx, digest);
    func_0204ee0c(&ctx);
    func_0204ec64(&ctx, outer, 0x40);
    func_0204ec64(&ctx, digest, 0x14);
    func_0204ed50(&ctx, output);
}
