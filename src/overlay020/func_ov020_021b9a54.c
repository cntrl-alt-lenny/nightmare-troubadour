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

extern Ov020CardList gOv020_CardList;

void func_ov020_021b9a54(int order) {
    u32 i;

    for (i = 0; i < gOv020_CardList.count; i++) {
        if (order == (gOv020_CardList.areaAndOrder[i] >> 8)) {
            gOv020_CardList.chosen = i;
            return;
        }
    }
    gOv020_CardList.chosen = -1;
}
