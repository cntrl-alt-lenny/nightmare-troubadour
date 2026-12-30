typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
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
/* Empty parameter list: the definition names two parameters, but this caller passes a third (the effect id). */
extern int func_ov020_021c05c8(int player, int slot, int unused);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c6c50(int player, int slot);

int Ov020_FitsSlotTakeControlFaceUpByRule(Ov020Effect *effect, int player, int slot) {
    int kind;

    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (func_ov020_021c05c8(player, slot, effect->id) == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    kind = func_ov020_021c6c50(player, slot);
    switch (effect->id) {
    case 0x13b0:
        return kind == 7;
    case 0x14cd:
        return kind == 3;
    case 0x14ce:
        return kind == 1;
    default:
        return 1;
    }
}
