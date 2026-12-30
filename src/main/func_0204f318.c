typedef struct {
    unsigned int h[5];
    unsigned int countLo;
    unsigned int countHi;
    int unk1c;
    unsigned char buf[0x40];
    int unk60;
    int unk64;
} Sha1Ctx;

extern int func_0204fa98(Sha1Ctx *ctx);
extern int func_0204f8f0(Sha1Ctx *ctx, const unsigned char *data, unsigned int len);
extern int func_0204f9dc(Sha1Ctx *ctx, unsigned char *digest);

void func_0204f318(unsigned char *output, const unsigned char *data, int size,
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
        func_0204fa98(&ctx);
        func_0204f8f0(&ctx, key, keySize);
        func_0204f9dc(&ctx, digest);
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
    func_0204fa98(&ctx);
    func_0204f8f0(&ctx, inner, 0x40);
    func_0204f8f0(&ctx, data, size);
    func_0204f9dc(&ctx, digest);
    func_0204fa98(&ctx);
    func_0204f8f0(&ctx, outer, 0x40);
    func_0204f8f0(&ctx, digest, 0x14);
    func_0204f9dc(&ctx, output);
}
