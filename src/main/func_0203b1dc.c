typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    char pad4[8];
    u16 unkC;
    u16 unkE;
} Header;

extern void *func_0203adf4(Header *header, int index);

void *func_0203b1dc(Header *header, u32 signature, u32 blockSignature) {
    if (header->unk0 == signature) {
        u32 i;

        for (i = 0; i < header->unkE; i++) {
            u32 *block = func_0203adf4(header, i);

            if (*block == blockSignature) {
                return block;
            }
        }
    }
    return 0;
}
