typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    u8 pad8[0x18 - 0x8];
    int unk18;
    int slot;
    int otherSlot;
} Ov020Battle;

typedef struct {
    u8 pad0[0x9f0];
    int unk9F0;
} Unk_0228204c;

typedef struct {
    int attackerCopy;
    int attackerCount;
    int targetCopy[5];
    int targetCount[5];
    int canAttack[5];
} AttackSnapshot;

extern Ov020Battle gOv020_Battle;
extern Unk_0228204c data_ov020_0228204c;
extern AttackSnapshot data_ov020_0227f9f0;

extern void func_ov020_02232e70(AttackSnapshot *snapshot);
extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int func_ov020_02232c54(int player);
extern void func_ov020_021da88c(int a, int b);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_02231238(int player) {
    int other = gOv020_Battle.other;
    int event = gOv020_Battle.unk18 ? 0x13 : 0x12;
    int slot;
    int opponent;
    int id;
    int active;

    switch (data_ov020_0228204c.unk9F0) {
    case 0:
        func_ov020_02232e70(&data_ov020_0227f9f0);
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 1:
        if (Ov020_CountActiveCards(0x1469) != 0) {
            Ov020_QueueAddPlayerEffect(player, 0x1469, 1,
                    (u16)(func_ov020_021ca8b8(player, gOv020_Battle.slot)->player +
                          (func_ov020_021ca8b8(player, gOv020_Battle.slot)->index << 1)));
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 2:
        opponent = 1 - player;
        for (slot = 5; slot < 10; slot++) {
            if (func_ov020_021ca8b8(opponent, slot)->id == 0x1381 &&
                    (~((func_ov020_021ca8b8(opponent, slot)->unk14 >> 1) & 1) &
                     (func_ov020_021ca8b8(opponent, slot)->unkC &
                      ~((func_ov020_021ca8b8(opponent, slot)->unk14 >> 5) & 1))) != 0 &&
                    func_ov020_021bcb5c(player, gOv020_Battle.slot, opponent, slot) == 0) {
                func_ov020_021ddc08(opponent, func_ov020_021ca8b8(opponent, slot)->id, slot);
                Ov020_QueueAddSlotEffect(player, gOv020_Battle.slot,
                        (u16)((u8)opponent | ((u8)slot << 8)), 7, 0);
            }
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 3:
        if (func_ov020_02232c54(player) != 0) {
            return 0;
        }
        if (gOv020_Battle.unk18 == 0) {
            func_ov020_021da88c(1, 1);
        }
        active = 0;
        id = func_ov020_021ca8b8(player, gOv020_Battle.slot)->id;
        switch (id) {
        case 0x158d:
            if (event == 0x12) {
                active = 1;
            }
            break;
        case 0x154c:
            active = 1;
            break;
        }
        if (active) {
            func_ov020_021e04ec((((u32)player << 31) & 0x80000000) |
                                        (((u32)event << 25) & 0x7e000000) | 0x200000 |
                                        (((u32)gOv020_Battle.slot << 16) & 0x1f0000) |
                                        (func_ov020_021ca8b8(player, gOv020_Battle.slot)->id & 0xffff),
                    (u16)(func_ov020_021ca8b8(player, gOv020_Battle.slot)->player +
                          (func_ov020_021ca8b8(player, gOv020_Battle.slot)->index << 1)),
                    0);
        }
        for (slot = 5; slot < 10; slot++) {
            id = func_ov020_021ca8b8(other, slot)->id;
            if ((id == 0x13f9 || (id == 0x153f && event == 0x12)) &&
                    (~((func_ov020_021ca8b8(other, slot)->unk14 >> 1) & 1) &
                     (func_ov020_021ca8b8(other, slot)->unkC &
                      ~((func_ov020_021ca8b8(other, slot)->unk14 >> 5) & 1))) != 0) {
                func_ov020_021e04ec((((u32)other << 31) & 0x80000000) |
                                            (((u32)event << 25) & 0x7e000000) | 0x200000 |
                                            (((u32)slot << 16) & 0x1f0000) |
                                            (func_ov020_021ca8b8(other, slot)->id & 0xffff),
                        (u16)(func_ov020_021ca8b8(other, slot)->player +
                              (func_ov020_021ca8b8(other, slot)->index << 1)),
                        0);
            }
        }
        func_ov020_02220e5c((u16)event, 0);
        data_ov020_0228204c.unk9F0++;
        return 0;
    }
    return func_ov020_02232c54(player) == 0;
}
