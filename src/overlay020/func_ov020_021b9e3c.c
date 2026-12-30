typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    int chosen;
    u32 count;
} Ov020CardList;

extern Ov020CardList gOv020_CardList;
extern u16 gOv020_CardListAreas[];

int func_ov020_021b9e3c(void) {
    return gOv020_CardListAreas[gOv020_CardList.chosen] & 0x1f;
}
