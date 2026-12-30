typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} Ov020EffectEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u8 pad4[0x14 - 0x4];
    Ov020EffectEvent event;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov020_ResolveStumbling(Ov020Effect *effect) {
    Ov020EffectEvent *event = &effect->event;

    if (effect->event.copy == func_ov020_021ca8b8(event->player, event->slot)->unk0_13
                    + func_ov020_021ca8b8(event->player, event->slot)->unk0_22 * 2 &&
            func_ov020_021ca8b8(event->player, event->slot)->unkC != 0 &&
            func_ov020_021ca8b8(event->player, event->slot)->unk8 == 0) {
        Ov020_TryChangePosition(effect, event->player, event->slot, 0, 0);
    }
    return 0;
}
