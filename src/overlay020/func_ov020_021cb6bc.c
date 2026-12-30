typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
} UnkCommandQueue;

extern UnkCommandQueue gOv020_CommandQueue;
extern u32 Ov020_FindCard(u32 copy);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bdbe4(int copy);
extern void *Ov020_GetCardWordByCopy(int copy);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cb6bc(void) {
    int player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    int area;
    int copy;
    u32 location;
    int index;

    copy = gOv020_CommandQueue.unk4;
    area = gOv020_CommandQueue.unk2;
    location = Ov020_FindCard(copy);
    index = 0;
    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (area == 11 || area >= 16) {
            gOv020_CommandQueue.unk80c = 0;
            return;
        }
        if (player == (location & 0xff) && area == (((u16)location >> 8) & 0xff)) {
            index = (u16)(location >> 16);
        } else if (area <= 10) {
            if (func_ov020_021ca8b8(player, area)->card.id == 0) {
                gOv020_CommandQueue.unk80c = 0;
                return;
            }
        }
        if (area == 14 && func_ov020_021bdbe4(copy) == 0x1571) {
            u32 *word = Ov020_GetCardWordByCopy(copy);
            *word &= ~0x20000;
        }
        Ov020_StartScreenCommand(0x22, player, area, index);
        gOv020_CommandQueue.unk810++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x22) == 0) {
            gOv020_CommandQueue.unk80c = 0;
        }
        return;
    }
}
