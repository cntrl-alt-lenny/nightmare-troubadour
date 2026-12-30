typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
    u8 pada08[0x24];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern int Ov020_AskYesNo(int text);
extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c508(Ov020SlotTest test);
extern int func_ov020_0222c4dc(void);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_EndEventGroup(void);
extern int Ov020_FitsSlotOpposingFaceUpGroupEffect(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveJudgmentOfAnubis(Ov020Effect *effect, Ov020Effect *previous) {
    int player;
    int slot;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_ResolveNegateAndDestroyEffect(effect, previous);
        return 0x7f;
    case 0x7f:
        if (Ov020_CountSlotsWhere(effect, Ov020_FitsSlotOpposingFaceUpGroupEffect) == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unka04 = 1;
        } else {
            Ov020_AskYesNo(0x68);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0228204c.unka04 == 0) {
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] == 1) {
            func_ov020_0224e1c8(effect->player, effect->id, Ov020_FitsSlotOpposingFaceUpGroupEffect);
        } else {
            func_ov020_0222c508(Ov020_FitsSlotOpposingFaceUpGroupEffect);
        }
        return 0x7d;
    case 0x7d:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7f;
        }
        player = data_ov020_0228204c.unka2c;
        slot = data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34;
        Ov020_BeginEventGroup();
        Ov020_DestroySlot(effect, player, slot);
        Ov020_DealEffectDamage(effect, 1 - effect->player, Ov020_GetSlotAttack(player, slot));
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
