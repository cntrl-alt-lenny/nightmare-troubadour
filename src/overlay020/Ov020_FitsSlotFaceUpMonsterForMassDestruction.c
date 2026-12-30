typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 pad4[2];
    u16 unk8;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021c023c(Ov020Effect *card, int side, int slot, int check);
extern int func_ov020_021c6c50(int player, int slot);
extern int func_ov020_021bccb0(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);

int Ov020_FitsSlotFaceUpMonsterForMassDestruction(Ov020Effect *effect, int player, int slot) {
    int type;

    if (slot >= 5) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk0 == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (func_ov020_021c023c(effect, player, slot, 0) == 0) {
        return 0;
    }
    type = func_ov020_021c6c50(player, slot);
    switch (effect->id) {
    case 0x1542:
        return 1;
    case 0x1236:
    case 0x166d:
        return func_ov020_021bccb0(player, slot) > 0;
    case 0x14e4:
        return func_ov020_021c6fc0(player, slot) <= effect->unk8;
    case 0x1233:
        return type == 15;
    case 0x123a:
        return type == 7;
    case 0x123c:
        return type == 10;
    case 0x123d:
        return type == 6;
    case 0x123e:
        return type == 8;
    case 0x1304:
        return type == 18;
    case 0x1305:
        return type == 3;
    case 0x161c:
        return type == effect->unk8;
    }
    return 0;
}
