typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
    u8 pad9BC[0xa3c - 0x9bc];
    int unkA3C;
} Unk_0228204c;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsMonster(int id);
extern int func_0202a434(int id);
extern int func_ov020_021efeb0(Ov020Effect *effect, Ov020Effect *other);
extern int func_ov020_021c2c04(int player, int slot);
extern int func_ov020_021c27a8(int player, int slot);
extern int func_ov020_021c26cc(int player, int slot);
extern int func_ov020_021c23cc(int player, int slot);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern int Ov020_HasPlayerStartedEffect(u16 id);

int func_ov020_0222cbc4(u16 card, int player, int slot) {
    Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);
    int actions = 0;

    if (slot > 4) {
        return actions;
    }
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        if (Card_IsMonster(card) && entry->unkC && func_0202a434(card)) {
            Ov020Effect effect = {0};

            effect.id = card;
            effect.player = (u16)player;
            effect.swapPlayer = 1;
            effect.slot = (u16)slot;
            effect.event = 0;
            effect.unk2_12 = 3;
            effect.copy = (u16)(func_ov020_021ca8b8(player, slot)->card.copyLow +
                func_ov020_021ca8b8(player, slot)->card.copyHigh * 2);
            data_ov020_0228204c.unkA3C = 4;
            if (func_ov020_021efeb0(&effect, 0)) {
                actions |= 8;
            }
        }
        return actions;
    }
    switch (data_ov020_0228204c.unk9B8) {
    case 2:
    case 4:
        if (func_ov020_021c2c04(player, slot)) {
            if (player == gOv020_DuelInfo.localPlayer) {
                data_ov020_0228204c.unkA3C = 0x10;
            }
        } else if (func_ov020_021c27a8(player, slot)) {
            if (entry->unkC) {
                if (entry->unk8) {
                    actions |= 0x100;
                } else {
                    actions |= 0x200;
                }
            } else {
                if (!entry->unk8) {
                    actions |= 0x200;
                }
                if (func_ov020_021c26cc(player, slot)) {
                    actions |= 0x20;
                }
            }
        }
        break;
    case 3:
        if (!func_ov020_021c23cc(player, slot)) {
            data_ov020_0228204c.unkA3C = 7;
            if (func_ov020_021c2248(player, slot, 1)) {
                actions |= 1;
            }
        } else {
            data_ov020_0228204c.unkA3C = 8;
        }
        break;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC && Card_IsMonster(card) &&
        Ov020_HasPlayerStartedEffect(card)) {
        Ov020Effect effect = {0};

        effect.id = card;
        effect.player = (u16)player;
        effect.slot = (u16)slot;
        effect.event = 0;
        effect.unk2_12 = 3;
        effect.copy = (u16)(func_ov020_021ca8b8(player, slot)->card.copyLow +
            func_ov020_021ca8b8(player, slot)->card.copyHigh * 2);
        data_ov020_0228204c.unkA3C = 4;
        if (func_ov020_021efeb0(&effect, 0)) {
            actions |= 8;
        }
    }
    return actions;
}
