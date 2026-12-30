#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern u16 data_ov020_0227d1cc[];

extern int func_ov020_0223d3ec(void);
extern int func_ov020_0223d16c(void);
extern int func_ov020_0223d2e0(void);
extern int func_ov020_0223cd08(void);
extern int func_ov020_0223d148(void);
extern int func_ov020_0223cf9c(void);
extern int func_ov020_0223cd44(void);
extern int func_ov020_0223c8e8(void);
extern int func_ov020_0223c77c(void);
extern int func_ov020_0223c580(void);
extern int func_ov020_0223bef0(void);
extern int func_ov020_0223bd3c(void);
extern int func_ov020_0223d540(void);
extern int func_ov020_02255098(int kind, int a, int b, int c);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern void func_ov020_0223ec20(int player, int copy, int slot, int tributeCount);
extern void func_ov020_0223ef84(int player, int copy, int slot, int tributeCount, int summonFaceUp);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_021ddd08(u32 packed, int copy);

int func_ov020_0223b710(void) {
    int result;
    int i;
    int player;
    int slot;

    switch (data_ov020_0227d1c0.card) {
    case 0xfde:
    case 0xfdf:
    case 0xfe9:
        result = func_ov020_0223d3ec();
        break;
    case 0x111c:
        result = func_ov020_0223d16c();
        break;
    case 0x112e:
    case 0x128c:
        result = func_ov020_0223d2e0();
        break;
    case 0x1299:
        result = func_ov020_0223cd08();
        break;
    case 0x1386:
    case 0x1387:
    case 0x1388:
        result = func_ov020_0223d148();
        break;
    case 0x138a:
        result = func_ov020_0223cf9c();
        break;
    case 0x13e9:
        result = func_ov020_0223cd44();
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
        result = func_ov020_0223c8e8();
        break;
    case 0x147b:
        result = func_ov020_0223c77c();
        break;
    case 0x1578:
        result = func_ov020_0223c580();
        break;
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        result = func_ov020_0223bef0();
        break;
    case 0x13b5:
    case 0x154b:
        result = func_ov020_0223bd3c();
        break;
    default:
        result = func_ov020_0223d540();
        break;
    }
    if (result < 0) {
        data_ov020_0227d1c0.unk12_3 = 1;
        func_ov020_02255098(0x29, 0, 0, 0);
        return 1;
    }
    if (result == 1) {
        player = (data_ov020_0227d1c0.card == 0x1578) ^ data_ov020_0227d1c0.player;
        slot = Ov020_FindFreeMonsterZone(player);
        for (i = 0; i < data_ov020_0227d1c0.count; i++) {
            if (player == (u8)data_ov020_0227d1c0.unkC[i]
                    && Ov020_IsZoneUsable(player, (u8)(data_ov020_0227d1c0.unkC[i] >> 8))) {
                slot = (u8)(data_ov020_0227d1cc[i] >> 8);
                break;
            }
        }
        if (slot < 0) {
            func_ov020_02255098(0x29, 0, 0, 0);
        } else if (data_ov020_0227d1c0.unk12_1) {
            func_ov020_0223ec20(data_ov020_0227d1c0.player, data_ov020_0227d1c0.copy, slot,
                    data_ov020_0227d1c0.count);
        } else {
            func_ov020_0223ef84(data_ov020_0227d1c0.player, data_ov020_0227d1c0.copy, slot,
                    data_ov020_0227d1c0.count, data_ov020_0227d1c0.position == 0);
            if (data_ov020_0227d1c0.unk12_2) {
                Ov020_QueueSetPlayerFlag(data_ov020_0227d1c0.player, 0x11, 1);
            }
        }
        if (data_ov020_0227d1c0.card == 0x1488 && data_ov020_0227d1c0.unk12_1
                && Ov020_CountListableCards(1 - data_ov020_0227d1c0.player, 0x1488, 0)
                && Ov020_CountFreeMonsterZones(1 - data_ov020_0227d1c0.player) > 0
                && Ov020_CanSpecialSummon(1 - data_ov020_0227d1c0.player)) {
            int freeSlot = Ov020_FindFreeMonsterZone(data_ov020_0227d1c0.player);

            func_ov020_021ddd08((((unsigned int)data_ov020_0227d1c0.player << 31) & 0x80000000) | 0x200000
                    | ((freeSlot << 16) & 0x1f0000) | (data_ov020_0227d1c0.card & 0xffff),
                    data_ov020_0227d1c0.copy);
        }
        if (data_ov020_0227f9cc.phase == 2) {
            Ov020_QueueSetPlayerFlag(data_ov020_0227f9cc.turnPlayer, 0x13, 1);
        }
        return 1;
    }
    return 0;
}
