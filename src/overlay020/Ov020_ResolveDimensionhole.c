#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"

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
    u16 unk0[0x3e6];
} Unk_02281758;

extern Unk_02281758 data_ov020_02281758[];
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int Card_IsToken(int id);
extern int func_ov020_021c06bc(int player, int slot, int keptOnly);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot,
                                int faceUp, int battlePosition);
extern int Card_IsMonster(int id);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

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
                int removed = Ov020_GetSlot(player, area)->card.player +
                              Ov020_GetSlot(player, area)->card.index * 2;

                if (!Ov020_RemoveSlotFromPlay((Ov020Effect *)effect, player, area, 0x40)) {
                    return 0;
                }
                if (!Card_IsToken(Ov020_GetSlot(player, area)->card.id)) {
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
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            if (area == 0xf) {
                u16 value = data_ov020_02281758[player & 1].unk0[index];

                if ((u8)value == 0x40) {
                    u8 saved = value >> 8;
                    u8 slot = (saved & 0xf0) >> 4;
                    u8 bits = saved & 0xf;

                    Ov020_QueueMoveCopyToSlot(player, 0xf, copy, bits & 1, slot, (saved >> 1) & 1,
                                        (saved >> 2) & 1);
                    return 0x7f;
                }
            }
            return 0;
        case 0x7f:
            if (!Card_IsMonster(Ov020_GetCopyCardId(copy))) {
                Ov020_DestroySlotBySourceId(player, area, 0, 0);
                return 0;
            }
            if (player != side) {
                Ov020_QueueSetSlotFlag(player, area, 0, !(Ov020_GetSlot(player, area)->flags & 1));
            }
            Ov020_QueueSetSlotFlag(player, area, 0x14, 0);
            return 0;
        }
    }
    return 0;
}
