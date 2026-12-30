typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct AnmObj {
    char pad0[0x10];
    struct AnmObj *next;
    char pad14[5];
    u8 unk19;
    u16 unk1A[1];
} AnmObj;

void func_020372c0(u32 *bits, AnmObj *obj) {
    int i;

    while (obj != 0) {
        for (i = 0; i < obj->unk19; i++) {
            if (obj->unk1A[i] & 0x100) {
                bits[i >> 5] |= 1 << (i & 0x1f);
            }
        }
        obj = obj->next;
    }
}
