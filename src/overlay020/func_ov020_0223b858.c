typedef unsigned char u8;
typedef unsigned short u16;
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
    u8 pad0[0xa04];
    int unkA04;
    u8 padA08[0x50];
    int unkA58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern int gOv020_PlayerTypes[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_02244818(int player, int id);
extern int func_ov020_02245108(int player, int target, int slot, int a, int b);
extern u32 Card_GetType(int id);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForMonsterType(int text, int typeMask);

int func_ov020_0223b858(int player, int effectId) {
    if (data_ov020_0228204c.unkA58 == 0) {
        u32 types = -1;

        if (effectId == 0x161c) {
            int side;
            int slot;

            types = 0;
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= 4; slot++) {
                    if (func_ov020_021ca8b8(side, slot)->unk0 != 0 && func_ov020_021ca8b8(side, slot)->unkC != 0) {
                        types |= 1 << func_ov020_021c6c50(side, slot);
                    }
                }
            }
            types >>= 1;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            int type = 0;

            switch (effectId) {
            case 0x1357:
                if (func_ov020_02244818(player, 0x12e0)) {
                    type = 10;
                }
                if (func_ov020_02244818(player, 0x13aa)) {
                    type = 15;
                }
                break;
            case 0x1358: {
                int opponent = 1 - player;
                int slot = func_ov020_02245108(player, opponent, -1, 1, 0);

                if (slot >= 0) {
                    type = Card_GetType(func_ov020_021ca8b8(opponent, slot)->unk0);
                }
                break;
            }
            case 0x161c: {
                int opponent = 1 - player;
                int slot = func_ov020_02245108(player, opponent, -1, 1, 1);

                if (slot >= 0 && func_ov020_021ca8b8(opponent, slot)->unkC != 0) {
                    type = func_ov020_021c6c50(opponent, slot);
                }
                if (type == 0) {
                    for (slot = 0; slot <= 4; slot++) {
                        if (func_ov020_021ca8b8(opponent, slot)->unk0 != 0 && func_ov020_021ca8b8(opponent, slot)->unkC != 0) {
                            type = func_ov020_021c6c50(opponent, slot);
                            break;
                        }
                    }
                }
                if (type == 0) {
                    for (slot = 0; slot <= 4; slot++) {
                        if (func_ov020_021ca8b8(player, slot)->unk0 != 0 && func_ov020_021ca8b8(player, slot)->unkC != 0) {
                            type = func_ov020_021c6c50(player, slot);
                            break;
                        }
                    }
                }
                break;
            }
            }
            if (type == 0 || type >= 0x15) {
                type = Ov020_Random(0x14) + 1;
            }
            data_ov020_0228204c.unkA04 = type - 1;
        } else {
            Ov020_AskForMonsterType(0xf1, types);
        }
        data_ov020_0228204c.unkA58++;
        return 0;
    }
    data_ov020_02282a4c.unk6C = data_ov020_0228204c.unkA04;
    return 1;
}
