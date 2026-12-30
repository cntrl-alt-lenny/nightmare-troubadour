typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u32 unk0;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern UnkState data_ov020_02280274;
extern void Ov020_BeginEventGroup(void);
extern void Ov020_EndEventGroup(void);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_FlipCardByEffect(const Ov020Effect *effect, int player, int slot, int checkFlip);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);

int Ov020_ResolveDesertSunlight(Ov020Effect *effect) {
    int i;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        for (i = 0; i <= 4; i++) {
            if (Ov020_EffectStillFitsSlot(effect, effect->player, i)) {
                if (func_ov020_021ca8b8(effect->player, i)->unkC == 0) {
                    Ov020_FlipCardByEffect(effect, effect->player, i, 1);
                }
                if (func_ov020_021ca8b8(effect->player, i)->unk8 == 0) {
                    Ov020_TryChangePosition(effect, effect->player, i, 0, 1);
                }
            }
        }
        return 0x7e;
    case 0x7e:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
