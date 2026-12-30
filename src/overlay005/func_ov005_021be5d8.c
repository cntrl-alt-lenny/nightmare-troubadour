typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xb0];
    int unkb0;
    int unkb4;
} Unk021be5d8;

extern int G2S_GetBG3ScrPtr(void);
extern int Card_IsMonster(int id);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int func_ov005_021be334(Unk021be5d8 *arg0, u32 attribute);
extern int func_ov005_021be4f8(Unk021be5d8 *arg0, u32 type);
extern int func_ov005_021be414(Unk021be5d8 *arg0, u32 icon);
extern int func_ov005_021be2b4(void *unused);
extern int func_ov005_021be238(void *unused);

int func_ov005_021be5d8(Unk021be5d8 *arg0) {
    int offset;
    int x;
    u16 *map;
    u16 *cell;
    int level;
    int attack;
    int defence;
    int divisor;
    int i;

    offset = Card_IsMonster(arg0->unkb4) ? -6 : 0;
    func_ov005_021be334(arg0, Card_GetAttribute(arg0->unkb4));
    map = (u16 *)G2S_GetBG3ScrPtr() + (arg0->unkb0 * 3 + 4) * 32;
    x = offset + 0x1d;
    cell = map + x;
    cell[0] = (arg0->unkb0 * 4 + 0x1c1) | ((arg0->unkb0 + 2) << 12);
    cell[1] = (arg0->unkb0 * 4 + 0x1c2) | ((arg0->unkb0 + 2) << 12);
    cell[32] = (arg0->unkb0 * 4 + 0x1c3) | ((arg0->unkb0 + 2) << 12);
    cell[33] = (arg0->unkb0 * 4 + 0x1c4) | ((arg0->unkb0 + 2) << 12);

    if (Card_IsMonster(arg0->unkb4)) {
        func_ov005_021be4f8(arg0, Card_GetType(arg0->unkb4));
    } else {
        func_ov005_021be414(arg0, Card_GetIcon(arg0->unkb4));
    }
    map = (u16 *)G2S_GetBG3ScrPtr() + (arg0->unkb0 * 3 + 4) * 32;
    x = offset + 0x1b;
    cell = map + x;
    cell[0] = (arg0->unkb0 * 4 + 0x1d5) | ((arg0->unkb0 + 7) << 12);
    cell[1] = (arg0->unkb0 * 4 + 0x1d6) | ((arg0->unkb0 + 7) << 12);
    cell[32] = (arg0->unkb0 * 4 + 0x1d7) | ((arg0->unkb0 + 7) << 12);
    cell[33] = (arg0->unkb0 * 4 + 0x1d8) | ((arg0->unkb0 + 7) << 12);

    if (Card_IsMonster(arg0->unkb4)) {
        level = Card_GetLevel(arg0->unkb4);
        attack = Card_GetAttack(arg0->unkb4);
        defence = Card_GetDefence(arg0->unkb4);
        func_ov005_021be2b4(arg0);
        func_ov005_021be238(arg0);

        map = (u16 *)G2S_GetBG3ScrPtr() + (arg0->unkb0 * 3 + 4) * 32;
        map[25] = 0xc1eb;
        map = (u16 *)G2S_GetBG3ScrPtr() + (arg0->unkb0 * 3 + 4) * 32 + 26;
        map[0] = 0xc1e9;
        map[32] = 0xc1ea;

        map = (u16 *)G2S_GetBG3ScrPtr() + (arg0->unkb0 * 3 + 5) * 32 + 25;
        if (level < 0 || level >= 13) {
            level = 0;
        }
        map[0] = (level + 0x1ee) | 0x1000;

        map = (u16 *)G2S_GetBG3ScrPtr() + (arg0->unkb0 * 3 + 4) * 32 + 27;
        divisor = 1000;
        for (i = 0; i < 4; i++) {
            if (attack >= divisor || (attack == 0 && divisor == 1)) {
                map[i] = (attack % (divisor * 10) / divisor + 0x1ee) | 0x1000;
            }
            divisor /= 10;
        }

        map = (u16 *)G2S_GetBG3ScrPtr() + (arg0->unkb0 * 3 + 5) * 32 + 27;
        divisor = 1000;
        for (i = 0; i < 4; i++) {
            if (defence >= divisor || (defence == 0 && divisor == 1)) {
                map[i] = (defence % (divisor * 10) / divisor + 0x1ee) | 0x1000;
            }
            divisor /= 10;
        }
    }
    return 1;
}
