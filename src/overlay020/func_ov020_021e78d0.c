typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6828(int player, int slot, int exclude);
extern int func_ov020_021c05c8(int player, int slot, int unused);
extern int func_ov020_021bcfa0(int player, int slot, int sourceId);
extern int Card_HasSameName(int first, int second);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Card_IsNinja(int id);
extern int func_ov020_021c6c60(int player, int slot);
extern int func_ov020_021be910(int player, int slot);
extern int Card_GetFrame(int id);
extern int func_ov020_021e87fc(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c63d4(int a, int b, int c);

int func_ov020_021e78d0(Ov020Effect *effect, int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->id;
    int type = func_ov020_021c6828(player, slot,
        effect->slot > 10 ? 0 : func_ov020_021ca8b8(effect->player, effect->slot)->unk4);

    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x10d6:
    case 0x10dd:
    case 0x10df:
    case 0x10e0:
    case 0x10e7:
    case 0x1237:
    case 0x1238:
    case 0x1309:
    case 0x131a:
    case 0x13e3:
    case 0x13e9:
    case 0x13ea:
    case 0x13f3:
    case 0x13f4:
    case 0x1408:
    case 0x145b:
    case 0x145c:
    case 0x145d:
    case 0x149d:
    case 0x150d:
    case 0x15e3:
    case 0x15ea:
    case 0x15eb:
    case 0x1625:
    case 0x165c:
    case 0x165d:
    case 0x165e:
    case 0x165f:
    case 0x1660:
    case 0x1661:
    case 0x1663:
    case 0x1841:
    case 0x1842:
    case 0x1846:
        return 1;
    case 0x1231:
    case 0x1514:
        return effect->player == player ? 1 : -1;
    case 0x1318:
        return effect->player == player;
    case 0x1322:
    case 0x1466:
        if (effect->player != player && func_ov020_021c05c8(player, slot, effect->id) != 0) {
            return 1;
        }
        return -1;
    case 0x18d1:
        return effect->player != player;
    case 0xfee:
        if (id != 0x10bc) {
            return 0;
        }
        if (effect->player != player) {
            return -1;
        }
        return func_ov020_021bcfa0(player, slot, 0xfee) != 0 ? -1 : 1;
    case 0x10e3:
        return Card_HasSameName(id, 0xfe4) != 0 || id == 0xfe5;
    case 0x1232:
        return id == 0x1114;
    case 0x12d3:
        return id == 0x1296;
    case 0x1467:
        return id == 0xfc9 || id == 0x129e || id == 0x142d;
    case 0x1496:
        return id == 0x1414;
    case 0x150a:
        if (effect->unk2_12 == 1) {
            return Ov020_GetSlotAttack(player, slot) < 1300;
        }
        return 1;
    case 0x159e:
        return Ov020_GetSlotAttack(player, slot) <= 1000;
    case 0x16cc:
        return Card_IsNinja(id);
    case 0x1759:
        return func_ov020_021c6c60(player, slot) == 1;
    case 0x17a0:
        if (effect->player != player) {
            return 0;
        }
        if (func_ov020_021be910(player, slot) == 0) {
            return 0;
        }
        return func_ov020_021c6c60(player, slot) <= 3;
    case 0x17fa:
        if (func_ov020_021c6c60(player, slot) > 6) {
            return 0;
        }
        return Card_GetFrame(id) == 2;
    case 0x17fb:
        if (func_ov020_021c6c60(player, slot) > 6) {
            return 0;
        }
        return Card_GetFrame(id) == 3;
    case 0x15b0:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x1580) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x15b3:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x1580 && id != 0x15b0) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x15ce:
    case 0x15cf:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x15cd) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x15d1:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x15d0) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x15d3:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x15d2) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x15d5:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x15d4) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x15d6:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x15d7) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x15d7:
        if (effect->player != player) {
            return -1;
        }
        if (id != 0x15d6) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x1620:
        if (id != 0x160a) {
            return -1;
        }
        return func_ov020_021e87fc(effect, player, slot);
    case 0x1693:
        return func_ov020_021e87fc(effect, player, slot);
    case 0x10d7:
    case 0x10d8:
        return type == 10;
    case 0x10eb:
    case 0x12c6:
        return type == 7;
    case 0x10de:
    case 0x14ed:
        return type == 17;
    case 0x10ec:
        return type == 9;
    case 0x10ee:
        return type == 14;
    case 0x10e2:
        return type == 19;
    case 0x10d3:
    case 0x1392:
    case 0x13f6:
    case 0x149f:
    case 0x150c:
        return type == 15;
    case 0x10e9:
        return type == 18;
    case 0x10e1:
        return type == 1;
    case 0x10ed:
        return type == 16;
    case 0x10dc:
        return type == 13;
    case 0x10e5:
        return type == 12;
    case 0x10e8:
        return type == 2;
    case 0x10da:
        return type == 11;
    case 0x10d5:
        return type == 3;
    case 0x130d:
    case 0x130e:
        return type != 7;
    case 0x10ea:
        return func_ov020_021c63d4(player, slot, 5);
    case 0x10db:
        return func_ov020_021c63d4(player, slot, 3);
    case 0x1234:
    case 0x12ee:
        return func_ov020_021c63d4(player, slot, 4);
    case 0x10d9:
    case 0x1242:
        return func_ov020_021c63d4(player, slot, 1);
    case 0x12ef:
        return func_ov020_021c63d4(player, slot, 6);
    case 0x10d4:
        return func_ov020_021c63d4(player, slot, 2);
    }
    return -1;
}
