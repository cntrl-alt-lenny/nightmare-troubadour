typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u8 pad4[8];
    u16 unkc;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[4];
    u32 unk9b8;
    u8 pad9bc[0x48];
    int unka04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern UnkCount data_ov020_0228105c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountFittingSlots(Ov020Effect *effect);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountFittingSlotsOf(Ov020Effect *effect, int player);
extern int func_ov020_021ed0c0(int id, int index);
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int func_ov020_021e9fa0(Ov020Effect *effect, Ov020Effect *previous) {
    u32 flags;
    int first;

    switch (data_ov020_02280274.unk4ac) {
    case 0:
        flags = 4;
        switch (effect->id) {
        case 0x1388:
            if (Ov020_CountFittingSlots(effect) != 0 && data_ov020_0228104c[effect->player & 1].unk0 > 1000) flags |= 1;
            if (data_ov020_0228104c[effect->player & 1].unk0 > 1) flags |= 2;
            break;
        case 0x1532:
            if (data_ov020_02281058[(1 - effect->player) & 1].unk0 != 0) flags |= 1;
            if (data_ov020_0228105c[(1 - effect->player) & 1].unk0 != 0) flags |= 2;
            break;
        case 0x161e:
            if (Ov020_CountFittingSlots(effect) != 0) flags |= 1;
            if (data_ov020_0228105c[(1 - effect->player) & 1].unk0 != 0) flags |= 2;
            break;
        case 0x1656:
            if (Ov020_CountFittingSlots(effect) != 0) flags |= 1;
            if (data_ov020_0228105c[(1 - effect->player) & 1].unk0 != 0) flags |= 2;
            break;
        case 0x1685:
            if (Ov020_CountFittingSlots(effect) != 0) flags |= 1;
            if (data_ov020_0228105c[(1 - effect->player) & 1].unk0 != 0) flags |= 2;
            break;
        case 0x1686:
            if (data_ov020_0228105c[effect->player & 1].unk0 != 0) flags |= 1;
            if (Ov020_CountListableCards(effect->player, effect->id, 0xe) != 0) flags |= 2;
            break;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unka04 = 2;
            switch (effect->id) {
            case 0x1532:
            case 0x1686:
                if (flags & 1) {
                    data_ov020_0228204c.unka04 = 0;
                } else if (flags & 2) {
                    data_ov020_0228204c.unka04 = 1;
                }
                break;
            case 0x1388:
                if ((flags & 2) && data_ov020_0228204c.unk9b0 == effect->player && data_ov020_0228204c.unk9b8 <= 3 &&
                    Ov020_CountMonsters(1 - effect->player) == 0) {
                    data_ov020_0228204c.unka04 = 1;
                } else if ((flags & 1) && Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                    data_ov020_0228204c.unka04 = 0;
                }
                break;
            case 0x161e:
            case 0x1685:
                if ((flags & 1) && Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                    data_ov020_0228204c.unka04 = 0;
                } else if (flags & 2) {
                    data_ov020_0228204c.unka04 = 1;
                }
                break;
            case 0x1656:
                if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                    data_ov020_0228204c.unka04 = 0;
                }
                break;
            }
        } else {
            first = func_ov020_021ed0c0(effect->id, 0);
            func_ov020_021b88fc(0x103, first, func_ov020_021ed0c0(effect->id, 1), 0x1ac, 0, flags);
        }
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        effect->unkc = data_ov020_0228204c.unka04 + 1;
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.unka04);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 2:
        if (effect->unkc == 3) return -1;
        if (effect->id == 0x1388 && effect->unkc == 1) {
            Ov020_QueueLoseLifePointsAsCost(effect->player, 1000);
        }
        return 1;
    }
    return 0;
}
