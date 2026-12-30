typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CountActiveCards(int id);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip);

int Ov020_ResolveDarknessApproaches(Ov020Effect *effect) {
    int location;
    int player;
    int slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        player = (u8)location;
        slot = (u8)((u16)location >> 8);
        if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
            Ov020_FlipCardByEffect(effect, player, slot, 0);
        }
    }
    return 0;
}
