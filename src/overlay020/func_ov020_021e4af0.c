typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 pad4[4];
    u16 unkC;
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
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Card_IsUnion(int id);
extern int func_ov020_021c6c60(int player, int slot);
extern int func_ov020_021c1980(int player, int slot, int mode);
extern int Card_IsMonster(int id);
extern int func_0202c180(int id);
extern int func_ov020_021be910(int player, int slot);
extern int Card_IsToken(int id);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Card_IsNinja(int id);
extern int func_ov020_021c1150(int player, int slot);

int func_ov020_021e4af0(Ov020Effect *effect, int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->id;

    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x1475:
        if (id == 0xfbc) {
            return 1;
        }
        if (func_ov020_021c6c50(player, slot) == 0x13) {
            return 1;
        }
        break;
    case 0x14fc:
        return id == 0x1414;
    case 0x157a:
        if (func_ov020_021c6c50(player, slot) == 7 && Ov020_GetSlotAttack(player, slot) <= 500) {
            return 1;
        }
        return 0;
    case 0x15f7:
        return Card_IsUnion(id);
    case 0x15ff:
        if (func_ov020_021c6c50(player, slot) == 0x12 && func_ov020_021c6c60(player, slot) >= 7 &&
                func_ov020_021c1980(player, slot, 1) != 0) {
            return 1;
        }
        return 0;
    case 0x16a2:
        if (Card_IsMonster(id) != 0 && func_0202c180(id) != 0) {
            return 1;
        }
        return 0;
    case 0x179f:
        if (func_ov020_021be910(player, slot) != 0 && Card_IsToken(id) == 0 &&
                Ov020_CanTribute(player, player, slot) != 0) {
            return 1;
        }
        return 0;
    case 0x17b8:
        if (func_ov020_021be910(player, slot) != 0 && func_ov020_021c6c60(player, slot) <= 2 &&
                Card_IsToken(id) == 0 && Ov020_CanTribute(player, player, slot) != 0) {
            return 1;
        }
        return 0;
    case 0x17f6:
        return id == 0xff8;
    case 0x17ff:
        return Card_IsNinja(id);
    case 0x1819:
        if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
            return 0;
        }
        return func_ov020_021c6c50(player, slot) == 0x12;
    case 0x1889:
        return func_ov020_021c6c50(player, slot) == 0xb;
    case 0x1890: {
        int i;
        for (i = 0; i <= 4; i++) {
            if (i == slot) {
                continue;
            }
            if (func_ov020_021ca8b8(player, i)->id != 0 && func_ov020_021ca8b8(player, i)->unkC != 0 &&
                    func_ov020_021ca8b8(player, i)->unk8 == 0) {
                return 1;
            }
        }
        return 0;
    }
    case 0x1893:
        if (func_ov020_021c6c50(player, slot) == 2 && Ov020_GetSlotAttack(player, slot) <= 2000 &&
                func_ov020_021c1150(player, slot) != 0) {
            return 1;
        }
        return 0;
    case 0x18cb:
        return func_ov020_021c6c60(player, slot) < effect->unkC;
    }
    return 0;
}
