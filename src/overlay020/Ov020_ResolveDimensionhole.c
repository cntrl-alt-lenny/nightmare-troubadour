#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[4];
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    char pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u16 unk0[0x3e6];
} Unk_02281758;

extern UnkState data_ov020_02280274;
extern Unk_02281758 data_ov020_02281758[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int Card_IsToken(int id);
extern int func_ov020_021c06bc(int player, int slot, int keptOnly);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern u32 Ov020_FindCard(u32 copy);
extern void func_ov020_021d4654(int sourcePlayer, int area, int copy, int targetPlayer, int slot,
                                int faceUp, int battlePosition);
extern int func_ov020_021bdbe4(int copy);
extern int Card_IsMonster(int id);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);

int Ov020_ResolveDimensionhole(Ov020EffectView *effect) {
    int copy, side;
    int player, area;
    u32 location;
    u16 index;

    if (effect->category == 0) {
        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0)) {
            location = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
            player = (u8)location;
            area = (u8)((u16)location >> 8);
            if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, area)) {
                int removed = func_ov020_021ca8b8(player, area)->unk0_13 +
                              func_ov020_021ca8b8(player, area)->unk0_22 * 2;

                if (!Ov020_RemoveSlotFromPlay((Ov020Effect *)effect, player, area, 0x40)) {
                    return 0;
                }
                if (!Card_IsToken(func_ov020_021ca8b8(player, area)->id)) {
                    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 0x21,
                            (u16)((u8)removed | ((u8)func_ov020_021c06bc(player, area, 1) << 8)));
                }
            }
        }
        return 0;
    }
    if (effect->targetCount == 2) {
        copy = effect->targets[0];
        side = effect->targets[1];
        location = Ov020_FindCard(copy);
        player = (u8)location;
        area = (u8)((u16)location >> 8);
        index = location >> 16;
        switch (data_ov020_02280274.unk4a0) {
        case 0x80:
            if (area == 0xf) {
                u16 value = data_ov020_02281758[player & 1].unk0[index];

                if ((u8)value == 0x40) {
                    u8 saved = value >> 8;
                    u8 slot = (saved & 0xf0) >> 4;
                    u8 bits = saved & 0xf;

                    func_ov020_021d4654(player, 0xf, copy, bits & 1, slot, (saved >> 1) & 1,
                                        (saved >> 2) & 1);
                    return 0x7f;
                }
            }
            return 0;
        case 0x7f:
            if (!Card_IsMonster(func_ov020_021bdbe4(copy))) {
                Ov020_DestroySlotBySourceId(player, area, 0, 0);
                return 0;
            }
            if (player != side) {
                func_ov020_021da788(player, area, 0, !(func_ov020_021ca8b8(player, area)->unk14 & 1));
            }
            func_ov020_021da788(player, area, 0x14, 0);
            return 0;
        }
    }
    return 0;
}
