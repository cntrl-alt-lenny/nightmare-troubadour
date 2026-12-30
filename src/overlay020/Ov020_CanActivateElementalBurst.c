typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_IsCardActiveAt(int a, int b, u32 c);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_CountSetBits(u32 mask);

int Ov020_CanActivateElementalBurst(Ov020Effect *effect) {
    int player;
    int slot;
    int mask = 0;
    int count = 0;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov020_CanTribute(effect->player, player, slot) != 0) {
                if (effect->player == player || Ov020_GetSlot(player, slot)->unkC != 0) {
                    if (Ov020_IsCardActiveAt(player, slot, 0x18c7) != 0) {
                        count++;
                    } else {
                        mask |= 1 << func_ov020_021c6474(player, slot);
                    }
                }
            }
        }
    }
    return count + Ov020_CountSetBits(mask & 0x78) >= 4;
}
