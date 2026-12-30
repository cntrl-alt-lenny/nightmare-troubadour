typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern int Card_IsToken(int id);
extern u32 Card_GetType(int id);

int func_ov020_021e9528(int player, int slot, int index) {
    int id;

    if (player != data_ov020_02280274.unk484->player) {
        return 0;
    }
    if (slot <= 4 || slot == 11) {
        id = Ov020_GetRawCardIdAt(player, slot, index);
        if (Card_IsToken(id) != 0) {
            return 0;
        }
        switch (Card_GetType(id)) {
        case 11:
        case 12:
        case 16:
            return 0x800;
        }
    }
    return 0;
}
