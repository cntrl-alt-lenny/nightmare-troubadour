typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int func_0202b314(int id);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern int func_ov020_02247f4c(int player, int attack, int defense);

int func_ov020_02247b6c(int player, int slot) {
    int stats[6];
    int id = func_ov020_021ca8b8(player, slot)->unk0;
    int i;
    int found;
    int position;

    switch (id) {
    case 0x1286:
    case 0x1370:
    case 0x1476:
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            return 1;
        }
        break;
    case 0x129a:
    case 0x12a3:
    case 0x1639:
    case 0x1743:
        return 0;
    case 0x13ad:
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            return 0;
        }
        break;
    case 0x13a7:
        if (data_ov020_0228104c[player & 1].unk0 > 2000) {
            return 0;
        }
        break;
    case 0x1451:
        if (func_ov020_021ca8b8(player, slot)->unkC != 0 && Ov020_CountMonsters(1 - player) == 0 &&
            Ov020_CountMonsters(player) > 1) {
            return 1;
        }
        break;
    case 0x147f:
        if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
            found = 0;
            for (i = 0; i <= 4; i++) {
                if (func_ov020_021ca8b8(1 - player, i)->unk0 != 0 &&
                    ((func_ov020_021ca8b8(1 - player, i)->unk14 >> 3) & 1)) {
                    found = 1;
                }
            }
            if (found) {
                for (i = 0; i <= 4; i++) {
                    if (func_ov020_021ca8b8(player, i)->unk0 != 0 &&
                        ((func_ov020_021ca8b8(player, i)->unk14 >> 3) & 1)) {
                        found = 0;
                    }
                }
                if (found) {
                    return 0;
                }
            }
        }
        break;
    case 0x147a:
        if (Ov020_CountFaceUpCardsOf(player, 0x146f) == 0) {
            return 1;
        }
        break;
    }
    if (func_0202b314(id) != 0 && func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 1;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
        func_ov020_021c73f0(player, slot, stats);
    } else {
        func_ov020_021ca8b8(player, slot)->unkC = 1;
        func_ov020_021c73f0(player, slot, stats);
        func_ov020_021ca8b8(player, slot)->unkC = 0;
    }
    position = func_ov020_02247f4c(player, stats[4], stats[5]);
    if (position == -1) {
        return -1;
    }
    return position;
}
