typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u8 pad6[2];
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern int Ov020_ResolveDestroyTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern int Ov020_EffectStillFitsSlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_ChangeEquipTarget(u16 equip, u16 target);

int Ov020_ResolveCyberRaider(Ov020Effect *effect, Ov020Effect *context) {
    int packed;

    switch (effect->targets[2]) {
    case 1:
        return Ov020_ResolveDestroyTarget(effect, context);
    case 2:
        if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player +
                func_ov020_021ca8b8(effect->player, effect->slot)->index * 2) {
            return 0;
        }
        if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
            packed = Ov020_GetTargetSlot(effect, 0);
            if (Ov020_EffectStillFitsSlot(effect, packed & 0xff, ((u16)packed >> 8) & 0xff) != 0) {
                Ov020_ChangeEquipTarget(packed, (u8)effect->player | ((u8)effect->slot << 8));
            }
        }
        return 0;
    }
    return 0;
}
