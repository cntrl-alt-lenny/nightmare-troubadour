#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern u16 data_ov020_0227f84c[];

extern int func_ov020_0223f7d4(void);
extern int func_ov020_0223f554(void);
extern int func_ov020_0223f6c8(void);
extern int func_ov020_0223f0f0(void);
extern int func_ov020_0223f530(void);
extern int func_ov020_0223f384(void);
extern int func_ov020_0223f12c(void);
extern int func_ov020_0223ecd0(void);
extern int func_ov020_0223eb64(void);
extern int func_ov020_0223e968(void);
extern int func_ov020_0223e2d8(void);
extern int func_ov020_0223e124(void);
extern int func_ov020_0223f928(void);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern void func_ov020_02241008(int player, int copy, int slot, int tributeCount);
extern void func_ov020_0224136c(int player, int copy, int slot, int tributeCount, int summonFaceUp);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_021dff9c(u32 packed, int copy);

int func_ov020_0223daf8(void) {
    int result;
    int i;
    int player;
    int slot;

    switch (data_ov020_0227f840.card) {
    case 0xfde:
    case 0xfdf:
    case 0xfe9:
        result = func_ov020_0223f7d4();
        break;
    case 0x111c:
        result = func_ov020_0223f554();
        break;
    case 0x112e:
    case 0x128c:
        result = func_ov020_0223f6c8();
        break;
    case 0x1299:
        result = func_ov020_0223f0f0();
        break;
    case 0x1386:
    case 0x1387:
    case 0x1388:
        result = func_ov020_0223f530();
        break;
    case 0x138a:
        result = func_ov020_0223f384();
        break;
    case 0x13e9:
        result = func_ov020_0223f12c();
        break;
    case 0x1466:
    case 0x1483:
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case 0x16c5:
    case 0x16c6:
    case 0x16c7:
    case 0x16c8:
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        result = func_ov020_0223ecd0();
        break;
    case 0x147b:
        result = func_ov020_0223eb64();
        break;
    case 0x1578:
        result = func_ov020_0223e968();
        break;
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        result = func_ov020_0223e2d8();
        break;
    case 0x13b5:
    case 0x154b:
        result = func_ov020_0223e124();
        break;
    default:
        result = func_ov020_0223f928();
        break;
    }
    if (result < 0) {
        data_ov020_0227f840.unk12_3 = 1;
        Ov020_StartScreenCommand(0x29, 0, 0, 0);
        return 1;
    }
    if (result == 1) {
        player = (data_ov020_0227f840.card == 0x1578) ^ data_ov020_0227f840.player;
        slot = Ov020_FindFreeMonsterZone(player);
        for (i = 0; i < data_ov020_0227f840.count; i++) {
            if (player == (u8)data_ov020_0227f840.unkC[i]
                    && Ov020_IsZoneUsable(player, (u8)(data_ov020_0227f840.unkC[i] >> 8))) {
                slot = (u8)(data_ov020_0227f84c[i] >> 8);
                break;
            }
        }
        if (slot < 0) {
            Ov020_StartScreenCommand(0x29, 0, 0, 0);
        } else if (data_ov020_0227f840.unk12_1) {
            func_ov020_02241008(data_ov020_0227f840.player, data_ov020_0227f840.copy, slot,
                    data_ov020_0227f840.count);
        } else {
            func_ov020_0224136c(data_ov020_0227f840.player, data_ov020_0227f840.copy, slot,
                    data_ov020_0227f840.count, data_ov020_0227f840.position == 0);
            if (data_ov020_0227f840.unk12_2) {
                Ov020_QueueSetPlayerFlag(data_ov020_0227f840.player, 0x11, 1);
            }
        }
        if (data_ov020_0227f840.card == 0x1488 && data_ov020_0227f840.unk12_1
                && Ov020_CountListableCards(1 - data_ov020_0227f840.player, 0x1488, 0)
                && Ov020_CountFreeMonsterZones(1 - data_ov020_0227f840.player) > 0
                && Ov020_CanSpecialSummon(1 - data_ov020_0227f840.player)) {
            int freeSlot = Ov020_FindFreeMonsterZone(data_ov020_0227f840.player);

            func_ov020_021dff9c((((unsigned int)data_ov020_0227f840.player << 31) & 0x80000000) | 0x200000
                    | ((freeSlot << 16) & 0x1f0000) | (data_ov020_0227f840.card & 0xffff),
                    data_ov020_0227f840.copy);
        }
        if (data_ov020_0228204c.phase == 2) {
            Ov020_QueueSetPlayerFlag(data_ov020_0228204c.turnPlayer, 0x13, 1);
        }
        return 1;
    }
    return 0;
}
