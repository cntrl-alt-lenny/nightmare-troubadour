#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern u16 data_ov020_0227d46c[];

extern int func_ov020_0223d674(void);
extern int func_ov020_0223d3f4(void);
extern int func_ov020_0223d568(void);
extern int func_ov020_0223cf90(void);
extern int func_ov020_0223d3d0(void);
extern int func_ov020_0223d224(void);
extern int func_ov020_0223cfcc(void);
extern int func_ov020_0223cb70(void);
extern int func_ov020_0223ca04(void);
extern int func_ov020_0223c808(void);
extern int func_ov020_0223c178(void);
extern int func_ov020_0223bfc4(void);
extern int func_ov020_0223d7c8(void);
extern int func_ov020_02255320(int kind, int a, int b, int c);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_IsZoneUsable(int player, int slot);
extern void func_ov020_0223eea8(int player, int copy, int slot, int tributeCount);
extern void func_ov020_0223f20c(int player, int copy, int slot, int tributeCount, int summonFaceUp);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_021dded0(u32 packed, int copy);

int func_ov020_0223b998(void) {
    int result;
    int i;
    int player;
    int slot;

    switch (data_ov020_0227d460.card) {
    case 0xfde:
    case 0xfdf:
    case 0xfe9:
        result = func_ov020_0223d674();
        break;
    case 0x111c:
        result = func_ov020_0223d3f4();
        break;
    case 0x112e:
    case 0x128c:
        result = func_ov020_0223d568();
        break;
    case 0x1299:
        result = func_ov020_0223cf90();
        break;
    case 0x1386:
    case 0x1387:
    case 0x1388:
        result = func_ov020_0223d3d0();
        break;
    case 0x138a:
        result = func_ov020_0223d224();
        break;
    case 0x13e9:
        result = func_ov020_0223cfcc();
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
        result = func_ov020_0223cb70();
        break;
    case 0x147b:
        result = func_ov020_0223ca04();
        break;
    case 0x1578:
        result = func_ov020_0223c808();
        break;
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        result = func_ov020_0223c178();
        break;
    case 0x13b5:
    case 0x154b:
        result = func_ov020_0223bfc4();
        break;
    default:
        result = func_ov020_0223d7c8();
        break;
    }
    if (result < 0) {
        data_ov020_0227d460.unk12_3 = 1;
        func_ov020_02255320(0x29, 0, 0, 0);
        return 1;
    }
    if (result == 1) {
        player = (data_ov020_0227d460.card == 0x1578) ^ data_ov020_0227d460.player;
        slot = Ov020_FindFreeMonsterZone(player);
        for (i = 0; i < data_ov020_0227d460.count; i++) {
            if (player == (u8)data_ov020_0227d460.unkC[i]
                    && Ov020_IsZoneUsable(player, (u8)(data_ov020_0227d460.unkC[i] >> 8))) {
                slot = (u8)(data_ov020_0227d46c[i] >> 8);
                break;
            }
        }
        if (slot < 0) {
            func_ov020_02255320(0x29, 0, 0, 0);
        } else if (data_ov020_0227d460.unk12_1) {
            func_ov020_0223eea8(data_ov020_0227d460.player, data_ov020_0227d460.copy, slot,
                    data_ov020_0227d460.count);
        } else {
            func_ov020_0223f20c(data_ov020_0227d460.player, data_ov020_0227d460.copy, slot,
                    data_ov020_0227d460.count, data_ov020_0227d460.position == 0);
            if (data_ov020_0227d460.unk12_2) {
                Ov020_QueueSetPlayerFlag(data_ov020_0227d460.player, 0x11, 1);
            }
        }
        if (data_ov020_0227d460.card == 0x1488 && data_ov020_0227d460.unk12_1
                && Ov020_CountListableCards(1 - data_ov020_0227d460.player, 0x1488, 0)
                && Ov020_CountFreeMonsterZones(1 - data_ov020_0227d460.player) > 0
                && Ov020_CanSpecialSummon(1 - data_ov020_0227d460.player)) {
            int freeSlot = Ov020_FindFreeMonsterZone(data_ov020_0227d460.player);

            func_ov020_021dded0((((unsigned int)data_ov020_0227d460.player << 31) & 0x80000000) | 0x200000
                    | ((freeSlot << 16) & 0x1f0000) | (data_ov020_0227d460.card & 0xffff),
                    data_ov020_0227d460.copy);
        }
        if (data_ov020_0227fc6c.phase == 2) {
            Ov020_QueueSetPlayerFlag(data_ov020_0227fc6c.turnPlayer, 0x13, 1);
        }
        return 1;
    }
    return 0;
}
