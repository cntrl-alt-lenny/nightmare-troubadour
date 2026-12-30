typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

extern Ov020CardWord gOv020_CardListCards[];

int func_ov020_022463dc(int effectId, int index) {
    if (effectId == 0x1366 || effectId == 0x137d || effectId == 0x15e6) {
        int id = gOv020_CardListCards[index].id;
        if (id == 0x13c3 || id == 0x1596) {
            return 1;
        }
    }
    return 0;
}
