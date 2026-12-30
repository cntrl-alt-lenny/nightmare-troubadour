typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    u16 command;
    s16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
} UnkCommandQueue;

typedef struct {
    u32 unk0;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 chain;
    u32 unk14;
} Ov020Slot;

typedef struct {
    int player;
    int other;
    int pad8[5];
    int slot;
    int otherSlot;
    u8 pad24[0xa0 - 0x24];
    Ov020Slot savedSlots[2];
} Ov020Battle;

extern UnkCommandQueue gOv020_CommandQueue;
extern Ov020Battle gOv020_Battle;
extern void func_ov020_021ca198(int player, int slot, int bit, int enabled);

void Ov020_CommandSetSlotFlag(void) {
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.a;
    int bit = gOv020_CommandQueue.b;
    int enabled = gOv020_CommandQueue.c;

    if (slot < 0) {
        if (player == gOv020_Battle.player && slot + 5 == gOv020_Battle.slot) {
            if (enabled != 0) {
                gOv020_Battle.savedSlots[0].unk14 |= 1 << bit;
            } else {
                gOv020_Battle.savedSlots[0].unk14 &= ~(1 << bit);
            }
        }
        if (player == gOv020_Battle.other && slot + 5 == gOv020_Battle.otherSlot) {
            if (enabled != 0) {
                gOv020_Battle.savedSlots[1].unk14 |= 1 << bit;
            } else {
                gOv020_Battle.savedSlots[1].unk14 &= ~(1 << bit);
            }
        }
    } else {
        func_ov020_021ca198(player, slot, bit, enabled);
    }
    gOv020_CommandQueue.active = 0;
}
