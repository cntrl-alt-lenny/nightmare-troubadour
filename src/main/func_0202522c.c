typedef struct {
    char pad0[0x1ca];
    unsigned short unk1ca_0 : 3;
    unsigned short unk1ca_3 : 1;
    unsigned short unk1ca_4 : 12;
} UnkStruct_0202522c;

void func_0202522c(void *arg) {
    UnkStruct_0202522c *sprite = arg;

    sprite->unk1ca_3 = 0;
}
