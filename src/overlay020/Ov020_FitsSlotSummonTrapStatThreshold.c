typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} UnkEventDetail;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u32 pad4[4];
    UnkEventDetail detail;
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
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);

int Ov020_FitsSlotSummonTrapStatThreshold(Ov020Effect *effect, int player, int slot) {
    if (player == effect->player) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if ((u16)(effect->event + 0xfffa) <= 1) {
        if (player != effect->detail.player) {
            return 0;
        }
        if (slot != effect->detail.slot) {
            return 0;
        }
        switch (effect->id) {
        case 0x12e4:
            return Ov020_GetSlotAttack(player, slot) >= 1000;
        case 0x124f:
            return func_ov020_021c6fc0(player, slot) <= 500;
        case 0x1250:
            return Ov020_GetSlotAttack(player, slot) <= 500;
        }
    }
    return 0;
}
