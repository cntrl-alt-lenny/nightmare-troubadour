typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    char pad0[0xf98];
    u32 unkf98;
} Unk_0228104c;

typedef struct {
    int player;
    char pad4[0x18];
    int slot;
} Ov020Battle;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern UnkState data_ov020_02280274;
extern Unk_0228104c data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02238c6c(int value);

int Ov020_ResolveRedirectAttackToFittingTarget(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (data_ov020_0228104c.unkf98 & 1) {
            return 0;
        }
        if (!((data_ov020_0228104c.unkf98 >> 1) & 1)) {
            return 0;
        }
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = target & 0xff;
            int slot = ((u16)target >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                if (func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->id != 0) {
                    Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x18,
                            gOv020_Battle.slot, slot, player);
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        func_ov020_02238c6c(1);
        return 0;
    default:
        return 0;
    }
}
