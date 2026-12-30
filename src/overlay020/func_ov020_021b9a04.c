typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    int chosen;
    u32 count;
    u8 pad10[0x200];
    u16 areaAndOrder[1];
} Ov020CardList;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

extern Ov020CardList gOv020_CardList;
extern Ov020CardWord gOv020_CardListCards[];

/* A miss returns the entry at count, just beyond the populated part. */
Ov020CardWord *func_ov020_021b9a04(int order) {
    u32 i;

    for (i = 0; i < gOv020_CardList.count; i++) {
        if (order == (gOv020_CardList.areaAndOrder[i] >> 8)) {
            return &gOv020_CardListCards[i];
        }
    }
    return &gOv020_CardListCards[i];
}
