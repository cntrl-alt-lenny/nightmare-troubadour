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
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021c0aac(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void func_ov020_021bd774(int player, int slot, int kindAndParameter, int pair, int value);
extern void func_ov020_021bd300(void);

void func_ov020_021cadac(void) {
    int player, slot, used, cleanup, cardId;

    player = (gOv020_CommandQueue.unk0 & 0x8000) ? 1 : 0;
    slot = gOv020_CommandQueue.unk2;
    used = gOv020_CommandQueue.unk4;
    cleanup = gOv020_CommandQueue.unk6;
    cardId = func_ov020_021ca8b8(player, slot)->card.id;
    if (used != 0) {
        func_ov020_021c0aac(player, slot);
        switch (cardId) {
        case 0xfa6:
        case 0xfa7:
            if (Ov020_SlotHasEffect(player, 0xb, cardId) == 0) {
                func_ov020_021bd774(player, 0xb, 1, 0xfa7, 0);
            }
            break;
        case 0xff8:
            if (Ov020_SlotHasEffect(player, 0xb, cardId) == 0) {
                func_ov020_021bd774(player, 0xb, 1, cardId, 0);
            }
            break;
        }
        if (cleanup != 0) {
            func_ov020_021bd300();
        }
    } else {
        func_ov020_021ca8b8(player, slot)->unk14 &= ~0x200000;
    }
    gOv020_CommandQueue.unk80c = 0;
}
