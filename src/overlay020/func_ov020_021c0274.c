typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x4bc];
    int unk4BC;
} UnkState;

extern UnkState data_ov020_02280274;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021c6c50(int player, int slot);

int func_ov020_021c0274(int player, int slot) {
    if (func_ov020_021ca8b8(player, slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 1;
    }
    if (data_ov020_02280274.unk4BC != 0) {
        return 1;
    }
    if (slot <= 4) {
        if (((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) == 0) {
            switch (func_ov020_021ca8b8(player, slot)->id) {
            case 0x1386:
            case 0x1387:
            case 0x1388:
                return 0;
            }
        }
        if (Ov020_CountActiveCards(0x128b) != 0) {
            return func_ov020_021c6c50(player, slot) != 1;
        }
    }
    return 1;
}
