typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
} Unk_021ca8b8;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveBlockAttack(Ov020Effect *effect) {
    int location;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &location) != 0) {
        int player = (u8)location;
        int slot = (u8)((u16)location >> 8);

        if (func_ov020_021ca8b8(player, slot)->unk8 == 0) {
            Ov020_TryChangePosition(effect, player, slot, 0, 0);
        }
    }
    return 0;
}
