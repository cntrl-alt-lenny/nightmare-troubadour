typedef unsigned short u16;

typedef struct {
    char unk0[8];
    u16 unk8 : 8;
    u16 unk9 : 1;
} Unk02096f9c;

extern Unk02096f9c data_02096f9c;

int func_020081ac(void) {
    return data_02096f9c.unk9;
}
