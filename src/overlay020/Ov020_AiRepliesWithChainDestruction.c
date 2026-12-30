typedef unsigned char u8;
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
    u32 unk0_13 : 19;
} UnkEventDetail;

extern UnkState data_ov020_02280274;
extern UnkEventDetail data_ov020_02280764[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_CountInDeck(int player, int cardId);

int Ov020_AiRepliesWithChainDestruction(Ov020Effect *effect) {
    u32 i;

    for (i = 0; i < data_ov020_02280274.unk4C8; i++) {
        switch (data_ov020_02280274.unk4D0[i]) {
        case 6:
        case 7:
        case 8:
            if (effect->player != data_ov020_02280764[i].player &&
                func_ov020_021ca8b8(data_ov020_02280764[i].player, data_ov020_02280764[i].slot)->unkC != 0 &&
                func_ov020_021c0274(data_ov020_02280764[i].player, data_ov020_02280764[i].slot) != 0 &&
                Ov020_GetSlotAttack(data_ov020_02280764[i].player, data_ov020_02280764[i].slot) <= 2000 &&
                Ov020_CountInDeck(data_ov020_02280764[i].player,
                    (u16)func_ov020_021ca8b8(data_ov020_02280764[i].player, data_ov020_02280764[i].slot)->id) != 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
