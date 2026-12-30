#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020EffectView;

typedef int (*Ov020SlotTest)(Ov020EffectView *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x9b8];
    int unk9b8;
    u8 pad9bc[0x48];
    int unka04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern Unk_Player data_ov020_0228105c[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_FitsSlotDestroyOpposingMonsters(Ov020EffectView *effect, int player, int slot);
extern int func_ov020_021e5638(Ov020EffectView *effect, int player, int slot);
extern int Ov020_CountSlotsWhere(Ov020EffectView *effect, Ov020SlotTest test);
extern int func_ov020_021c45c8(int player, int cardId);
extern int func_ov020_021ed0c0(int id, int index);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern int func_ov020_0222ba00(Ov020EffectView *effect, Ov020SlotTest test);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
extern int Ov020_QueueEffectDraw(int player, int count);

int Ov020_ResolveFuhRinKaZan(Ov020EffectView *self) {
    int mask, side;
    int a, b, c, d;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        mask = 0;
        if (Ov020_CountSlotsWhere(self, Ov020_FitsSlotDestroyOpposingMonsters)) mask |= 1;
        if (Ov020_CountSlotsWhere(self, func_ov020_021e5638)) mask |= 2;
        side = self->player;
        if (data_ov020_02281058[(1 - side) & 1].unk0) mask |= 4;
        if (data_ov020_0228105c[side & 1].unk0 >= 2) {
            if (data_ov020_0228204c.unk9b8 == 0 || func_ov020_021c45c8(1 - side, 0x178b) == 0) mask |= 8;
        }
        if (!mask) return 0;
        a = func_ov020_021ed0c0(self->id, 0);
        b = func_ov020_021ed0c0(self->id, 1);
        c = func_ov020_021ed0c0(self->id, 2);
        d = func_ov020_021ed0c0(self->id, 3);
        func_ov020_021b88fc(0x103, a, b, c, d, mask);
        return 0x7f;
    case 0x7f:
        Ov020_RequestCardListChoice(1 - self->player, self->id, data_ov020_0228204c.unka04);
        return 0x7e;
    case 0x7e:
        switch (data_ov020_0228204c.unka04) {
        case 0:
            Ov020_DestroySlots((Ov020Effect *)self, func_ov020_0222ba00(self, Ov020_FitsSlotDestroyOpposingMonsters));
            break;
        case 1:
            Ov020_DestroySlots((Ov020Effect *)self, func_ov020_0222ba00(self, func_ov020_021e5638));
            break;
        case 2:
            Ov020_RequestRandomDiscard(1 - self->player, 1, 2);
            break;
        case 3:
            Ov020_QueueEffectDraw(self->player, 2);
            break;
        }
        return 0;
    }
    return 0;
}
