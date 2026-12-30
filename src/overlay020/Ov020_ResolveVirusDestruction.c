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
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
} UnkState;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[1];
    u8 pad15C[0x670];
} UnkPlayer;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int turnCount;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d5e88(int player, int slot, int faceUp);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueWait(int threshold);
extern int Card_GetAttack(int id);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void func_ov020_021daea0(int player, int copy);
extern int Card_IsMonster(int id);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void Ov020_DestroyHandCard(int player, int index, const Ov020CardWord *card, int opposing);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveVirusDestruction(Ov020Effect *effect) {
    int i;
    int sign;
    int id;
    int other;

    other = 1 - effect->player;
    sign = 1;
    switch (effect->id) {
    case 0x123b:
        break;
    case 0x188c:
        sign = -1;
        break;
    }

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        for (i = 0; i < 5; i++) {
            id = func_ov020_021ca8b8(other, i)->card.id;
            if (id != 0) {
                if (func_ov020_021ca8b8(other, i)->unkC == 0) {
                    func_ov020_021d5e88(other, i, 1);
                    func_ov020_021ddb08(other, (u16)id);
                    Ov020_QueueWait(30);
                    if (sign * (Card_GetAttack(id) - 1500) >= 0) {
                        Ov020_DestroySlot(effect, other, i);
                    } else {
                        func_ov020_021d5e88(other, i, 0);
                    }
                } else if (sign * (Ov020_GetSlotAttack(other, i) - 1500) >= 0) {
                    Ov020_DestroySlot(effect, other, i);
                }
            }
        }
        data_ov020_02280274.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (data_ov020_02280274.targetIndex < data_ov020_02281058[other & 1].unk0) {
            u16 handId = data_ov020_0228104c[other & 1].hand[data_ov020_02280274.targetIndex].id;
            func_ov020_021ddb08(other, handId);
            func_ov020_021daea0(other,
                    data_ov020_0228104c[other & 1].hand[data_ov020_02280274.targetIndex].copyLow
                    + data_ov020_0228104c[other & 1].hand[data_ov020_02280274.targetIndex].copyHigh * 2);
            if (Card_IsMonster(handId) && sign * (Card_GetAttack(handId) - 1500) >= 0) {
                Ov020_DestroyHandCard(other, data_ov020_02280274.targetIndex,
                        Ov020_GetCardWord(other, 0xb, data_ov020_02280274.targetIndex), 1);
                return 0x7f;
            }
            data_ov020_02280274.targetIndex++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov020_QueueAddPlayerEffect(other, effect->id,
                (u16)(((u8)((data_ov020_0228204c.turnPlayer == effect->player) + 4) << 4) | 1), 0);
        return 0;
    }
    return 0;
}
