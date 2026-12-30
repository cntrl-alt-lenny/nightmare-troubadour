typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_e : 8;
    u32 index : 7;
    u32 unk0_1d : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
    int unk1C;
    int unk20;
    int unk24[5];
} Ov020AiState;

extern Ov020AiState data_ov020_0227f858;
extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];

extern int func_ov020_02248fa8(int player);
extern int func_ov020_0223cbec(int player, int copy);
extern int func_ov020_02246d1c(int player, int level, int cardId);
extern int func_ov020_022475bc(int player, int cardId, int faceUp, int arg3);
extern int func_ov020_022467ac(int player, int copy);
extern int func_ov020_02246904(int player, int cardId, int mode, int chosenCount, u16 *chosen);
extern void func_ov020_02249390(Unk_021ca8b8 (*backup)[5], int unusedPlayer);
extern void func_ov020_0224922c(int player);
extern int func_ov020_02249168(int player, int id, int position, int tributeCount, u16 *tributes);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern int func_ov020_02248ff0(int player);
extern int Ov020_CountMonsters(int player);
extern void func_ov020_02249314(Unk_021ca8b8 (*backup)[5], int player);

int func_ov020_02248c90(int player, int tributeFilter) {
    Unk_021ca8b8 backup[2][5];
    int stats[6];
    u16 tributes[4];
    u32 handIndex;
    int bestIndex = -1;
    int bestDamage = func_ov020_02248fa8(player);
    u32 bestLosses = data_ov020_0227f858.unk18;
    int valid;
    int chosen;
    int better;
    int id;
    int slot;
    int tributeCount;
    int damage;
    int packed;

    handIndex = 0;
    if (handIndex < data_ov020_02281058[player & 1].unk0) do {
        id = data_ov020_0228104c[player & 1].hand[handIndex].id;
        if (!(func_ov020_0223cbec(player, data_ov020_0228104c[player & 1].hand[handIndex].index * 2 +
                data_ov020_0228104c[player & 1].hand[handIndex].player) & 0x10)) {
            continue;
        }
        if (func_ov020_02246d1c(player, 2, (u16)id) != 0) {
            continue;
        }
        if (func_ov020_022475bc(player, id, 0, 0) == 1) {
            continue;
        }
        tributeCount = func_ov020_022467ac(player, data_ov020_0228104c[player & 1].hand[handIndex].index * 2 +
                data_ov020_0228104c[player & 1].hand[handIndex].player);
        valid = 1;
        if (tributeFilter == (tributeCount == 0)) {
            continue;
        }
        for (chosen = 0; chosen < tributeCount; chosen++) {
            packed = func_ov020_02246904(player, id, 0, chosen, tributes);
            if (packed < 0) {
                valid = 0;
                break;
            }
            tributes[chosen] = packed;
        }
        if (!valid) {
            continue;
        }
        better = 0;
        func_ov020_02249390(backup, player);
        func_ov020_0224922c(player);
        slot = func_ov020_02249168(player, id, 0, tributeCount, tributes);
        if (slot >= 0) {
            func_ov020_021c73f0(player, slot, stats);
        }
        damage = func_ov020_02248ff0(player);
        data_ov020_0227f858.unk1C = Ov020_CountMonsters(player);
        data_ov020_0227f858.unk20 = Ov020_CountMonsters(1 - player);
        func_ov020_02249314(backup, player);
        if (slot >= 0 && stats[4] >= 900 && data_ov020_0227f858.unk24[slot] != 0) {
            if (bestDamage < damage) {
                better = 1;
            }
            if (damage == bestDamage && bestLosses < data_ov020_0227f858.unk18) {
                if (data_ov020_0227f858.unk1C != 0) {
                    better = 1;
                }
            }
            if (better) {
                bestDamage = damage;
                bestLosses = data_ov020_0227f858.unk18;
                bestIndex = handIndex;
            }
        }
    } while (++handIndex < data_ov020_0228104c[player & 1].unkC);
    return bestIndex;
}
