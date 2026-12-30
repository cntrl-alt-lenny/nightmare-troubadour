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
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    int count;
    u8 pad4[0x7c8];
} UnkCount;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_QueueEffectDraw(int player, int count);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov020_ResolveMirageOfNightmare(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->index * 2 +
            func_ov020_021ca8b8(effect->player, effect->slot)->player) {
        return 0;
    }
    if (data_ov020_0228204c.unk9b0 != effect->player) {
        int count = 4 - data_ov020_02281058[effect->player & 1].count;

        if (count != 0 && Ov020_QueueEffectDraw(effect->player, count) != 0) {
            Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 0x11, count);
        }
    } else {
        int count = Ov020_GetSlotEffectValue(effect->player, effect->slot, effect->id);

        if (count > 0) {
            Ov020_RequestRandomDiscard(effect->player, 0, count);
        }
    }
    return 0;
}
