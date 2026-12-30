typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 0x4];
} UnkPlayer;

typedef struct {
    int attackerCopy;
    int attackerCount;
    int targetCopy[5];
    int targetCount[5];
    int canAttack[5];
} AttackSnapshot;

typedef struct {
    int player;
    int other;
    int direct;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int slot;
} Ov020Battle;

typedef struct {
    u8 pad0[0x9ec];
    int unk9EC;
    u32 unk9F0;
    u8 pad9F4[0xa04 - 0x9f4];
    int unkA04;
    u8 padA08[0xa18 - 0xa08];
    int unkA18;
    int unkA1C;
    int unkA20;
    u8 padA24[0xa2c - 0xa24];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
    u16 unk6e;
} Unk_02282a4c;

typedef int (*TargetFilter)(int player, int area, int index);

extern Unk_0228204c data_ov020_0228204c;
extern Ov020Battle gOv020_Battle;
extern AttackSnapshot data_ov020_0227f9f0;
extern int gOv020_PlayerTypes[];
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkPlayer data_ov020_0228104c[];

extern int func_ov020_021c2248(int player, int slot, int mode);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02232e70(AttackSnapshot *snapshot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
extern int Ov020_AskForCoinChoice(int text);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_02232c54(void);
extern void func_ov020_02238c34(int player, int slot, int count, int prediction);
extern void func_ov020_021dda04(int player, int amount);
extern int Ov020_FilterAttackTribute(int player, int area, int index);

int func_ov020_02231828(int player) {
    switch (data_ov020_0228204c.unk9F0) {
    case 0:
        if (gOv020_Battle.unkC != 0) {
            return 1;
        }
        if (func_ov020_021c2248(player, gOv020_Battle.slot, 1) == 0) {
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x1a, gOv020_Battle.slot, 1, 0);
            data_ov020_0228204c.unk9EC = 1;
            return 0;
        }
        func_ov020_02232e70(&data_ov020_0227f9f0);
        gOv020_Battle.unkC = 1;
        if (~((func_ov020_021ca8b8(player, gOv020_Battle.slot)->unk14 >> 1) & 1) &
            (func_ov020_021ca8b8(player, gOv020_Battle.slot)->unkC &
             ~((func_ov020_021ca8b8(player, gOv020_Battle.slot)->unk14 >> 5) & 1))) {
            switch (func_ov020_021ca8b8(player, gOv020_Battle.slot)->id) {
            case 0x127d:
            case 0x127e:
            case 0x127f:
            case 0x12a5:
                Ov020_QueueLoseLifePointsAsCost(player, 500);
                return 1;
            case 0x11cd:
                Ov020_QueueLoseLifePointsAsCost(player, 1000);
                return 1;
            case 0x128f:
            case 0x12a0:
                data_ov020_0228204c.unk9F0 = 100;
                return 0;
            case 0x1115:
                if (gOv020_PlayerTypes[player] == 1) {
                    data_ov020_0228204c.unkA04 = 0;
                } else {
                    Ov020_AskForCoinChoice(0x38);
                }
                data_ov020_0228204c.unk9F0 = 200;
                return 0;
            }
        }
        return 1;
    case 100:
        func_ov020_021b8a00(player, 0xe0);
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(player, 1, Ov020_FilterAttackTribute);
        } else {
            func_ov020_0222c5a4(Ov020_FilterAttackTribute);
        }
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 101:
        if (data_ov020_0228204c.unkA18 != 0 && data_ov020_0228204c.unkA20 == 0xb) {
            Ov020_TributeOwnSlot(data_ov020_0228204c.unkA2C,
                    data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34);
            data_ov020_0228204c.unk9F0++;
            return 0;
        }
        data_ov020_0228204c.unk9F0--;
        return 0;
    case 102:
        return func_ov020_02232c54() == 0;
    case 200:
        func_ov020_02238c34(player, gOv020_Battle.slot, 1, data_ov020_0228204c.unkA04 == 0);
        data_ov020_0228204c.unk9F0++;
        return 0;
    case 201:
        if (data_ov020_02282a4c.unk6e == 0) {
            func_ov020_021dda04(player, data_ov020_0228104c[player & 1].lifePoints >> 1);
        }
        return 1;
    }
    return 1;
}
