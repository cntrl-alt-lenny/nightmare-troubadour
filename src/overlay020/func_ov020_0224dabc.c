typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int func_0202b314(int id);
extern int func_ov020_0223cbec(int player, int copy);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern u32 Card_GetLevel(int id);
extern int Ov020_AiChooseHandMonsterPosition(int player, int cardId, int faceUp, int defaultPosition);
extern int Card_IsMonster(int id);

void func_ov020_0224dabc(int player) {
    u32 i;
    int id;
    int mask;
    int setMonster;

    i = 0;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            if (func_0202b314(data_ov020_0228104c[player & 1].hand[i].id)) {
                if (func_ov020_0223cbec(player,
                        data_ov020_0228104c[player & 1].hand[i].player +
                        data_ov020_0228104c[player & 1].hand[i].index * 2) & 0x40) {
                    func_ov020_0222c098(player, 11, i, 6);
                    return;
                }
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
    i = 0;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            id = data_ov020_0228104c[player & 1].hand[i].id;
            if ((int)Card_GetLevel(id) >= 5) {
                mask = func_ov020_0223cbec(player,
                        data_ov020_0228104c[player & 1].hand[i].player +
                        data_ov020_0228104c[player & 1].hand[i].index * 2);
                if (mask) {
                    setMonster = Ov020_AiChooseHandMonsterPosition(player, id, 0, 0);
                    if (setMonster) {
                        if (!(mask & 0x40)) {
                            setMonster = 0;
                        }
                    }
                    if (!setMonster) {
                        if (!(mask & 0x10)) {
                            setMonster = 1;
                        }
                    }
                    func_ov020_0222c098(player, 11, i, setMonster ? 6 : 4);
                    return;
                }
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
    i = 0;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            if (Card_IsMonster(data_ov020_0228104c[player & 1].hand[i].id)) {
                mask = func_ov020_0223cbec(player,
                        data_ov020_0228104c[player & 1].hand[i].player +
                        data_ov020_0228104c[player & 1].hand[i].index * 2);
                if (mask) {
                    func_ov020_0222c098(player, 11, i, (mask & 0x40) ? 6 : 4);
                    return;
                }
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
}
