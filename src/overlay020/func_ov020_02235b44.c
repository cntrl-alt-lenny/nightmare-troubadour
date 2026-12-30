#include "game/ov020_card_word.h"

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWordView;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
    u8 pad9B4[0x9b8 - 0x9b4];
    int unk9B8;
    int unk9BC;
    u8 pad9C0[0x9ec - 0x9c0];
    int unk9EC;
    int unk9F0;
    u8 pad9F4[0x9f8 - 0x9f4];
    int unk9F8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_02241118(int player, Ov020CardWordView *card, int faceUp, int position, u32 sourceAndFlags);
extern int func_ov020_02235e90(int player);
extern int func_ov020_02235e28(int player);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_0222d8b4(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02235b44(void) {
    int player = data_ov020_0228204c.unk9B0;
    int defenderSlot;
    int attackerSlot;
    int other;

    switch (data_ov020_0228204c.unk9F8) {
    case 0:
        data_ov020_0228204c.unk9BC = data_ov020_0228204c.unk9B8;
        data_ov020_0228204c.unk9F8++;
        return 0;
    case 1:
        if (Ov020_CountFreeMonsterZones(player) == 0) {
            return 1;
        }
        if (Ov020_CanSpecialSummon(player) == 0) {
            return 1;
        }
        if (Ov020_CountListableCards(player, 0x151e, 0) == 0) {
            return 1;
        }
        func_ov020_021b8a00(player, 0x11d);
        data_ov020_0228204c.unk9F8++;
        return 0;
    case 2:
        func_ov020_021b9ef0(player, 6, 0x151e, 0);
        data_ov020_0228204c.unk9F8++;
        return 0;
    case 3:
        func_ov020_02241118(player, (Ov020CardWordView *)Ov020_GetChosenListCard(), 1, 0, 0x151e << 16);
        data_ov020_0228204c.unk9F8++;
        return 0;
    case 4:
        attackerSlot = func_ov020_02235e90(player);
        other = 1 - player;
        defenderSlot = func_ov020_02235e28(other);
        if (attackerSlot >= 0 && defenderSlot >= 0 && func_ov020_021c2248(player, attackerSlot, 1) != 0 &&
            Ov020_CanAttackMonster(player, attackerSlot, other, defenderSlot, 1) != 0) {
            data_ov020_0228204c.unk9F8++;
            return 0;
        }
        return 1;
    case 5:
        if (data_ov020_0228204c.unk9BC == 3) {
            data_ov020_0228204c.unk9EC = 1;
            data_ov020_0228204c.unk9F0 = 0;
        }
        Ov020_QueueAddPlayerEffect(player, 0x151e, 4, 0);
        data_ov020_0228204c.unk9F8++;
        return 0;
    case 6:
        if (func_ov020_0222d8b4(player) != 0) {
            data_ov020_0228204c.unk9F8++;
        }
        return 0;
    case 7:
        if (data_ov020_0228204c.unk9BC != 3) {
            Ov020_QueueCommand((data_ov020_0228204c.unk9BC + 0xb) | (player != 0 ? 0x8000 : 0), 0, 0, 0);
        }
        data_ov020_0228204c.unk9F8++;
        return 0;
    }
    return 1;
}
