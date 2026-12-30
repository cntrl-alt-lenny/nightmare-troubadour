typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u8 pad4[0x14 - 0x4];
    u8 unk14;
} Ov020Effect;

extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

int Ov020_StartCheckSourceAndQueueActivation(Ov020Effect *effect) {
    u32 location = Ov020_FindCard(effect->unk14);

    if (effect->player == (u8)location && effect->slot == (u8)((u16)location >> 8)) {
        if ((u16)(location >> 16) == 0xffff) {
            Ov020_QueueSetSlotFlag(effect->player, effect->slot - 5, 4, 1);
        } else {
            Ov020_QueueSetSlotFlag(effect->player, effect->slot, 4, 1);
        }
    }
    return 1;
}
