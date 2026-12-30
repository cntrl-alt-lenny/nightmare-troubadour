#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u8 pad4[4];
    u16 targets[3];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    u8 pad0[0x298];
    Unk_Card unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7cc - 4];
} UnkCount;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    u32 unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_0228105c[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern int Ov020_ResolveReturnTargetToHand(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int Ov020_ResolveDarkScorpionChickTheYellow(Ov020EffectView *effect, Ov020EffectView *previous) {
    switch (effect->targets[2]) {
    case 1:
        return Ov020_ResolveReturnTargetToHand((Ov020Effect *)effect, (Ov020Effect *)previous);
    case 2:
        switch (data_ov020_02280274.unk4a0) {
        case 0x80:
            if (data_ov020_0228105c[(1 - effect->player) & 1].unk0 == 0) {
                return 0;
            }
            if (gOv020_PlayerTypes[effect->player] != 1) {
                func_ov020_021b9ef0(effect->player, 5, effect->id, 0);
            }
            return 0x7f;
        case 0x7f:
            if (data_ov020_0228105c[(1 - effect->player) & 1].unk0 < 2) {
                return 0;
            }
            func_ov020_021b88fc(0x126, 0x1b6, 0x1b7, 0, 0, 15);
            return 0x7e;
        case 0x7e:
            data_ov020_02280274.unk4a4 = data_ov020_0228204c.unkA04;
            Ov020_RequestCardListChoice(1 - effect->player, effect->id,
                    data_ov020_02280274.unk4a4 + 3);
            return 0x7d;
        case 0x7d:
            if (data_ov020_02280274.unk4a4 != 0) {
                int player = 1 - effect->player;
                Ov020_QueueCommand((player ? 0x8000 : 0) | 0x55, 0xd,
                        data_ov020_0228104c[player & 1].unk298[0].index * 2 +
                                data_ov020_0228104c[player & 1].unk298[0].player, 1);
            }
            return 0;
        }
    }
    return 0;
}
