typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 pad4[2];
    u16 unk8;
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

typedef struct {
    u8 pad0[0x4c8];
    u32 unk4C8;
    u32 pad4CC;
    u8 unk4D0[0x20];
} UnkState;

typedef struct {
    u32 unk0_0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 2;
    u32 unk0_15 : 1;
    u32 unk0_16 : 16;
} UnkEventDetail;

extern UnkState data_ov020_02280274;
extern UnkEventDetail data_ov020_02280764[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);

int Ov020_FitsSlotOpposingSummonEvent(Ov020Effect *effect, int player, int slot) {
    u32 i;

    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (effect->id == 0x1518) {
        if (Ov020_GetSlotAttack(player, slot) < 1500) {
            return 0;
        }
    }
    if (effect->unk8 == 0) {
        for (i = 0; i < data_ov020_02280274.unk4C8; i++) {
            switch (data_ov020_02280274.unk4D0[i]) {
            case 6:
            case 7:
            case 8: {
                UnkEventDetail *detail = &data_ov020_02280764[i];
                if (player == detail->player && slot == detail->slot) {
                    return effect->player != (detail->player ^ detail->unk0_15);
                }
                break;
            }
            }
        }
    } else {
        return func_ov020_021bcb5c(player, slot, effect->player, effect->slot) != 0;
    }
    return 0;
}
