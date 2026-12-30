typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c23cc(int player, int slot);
extern int func_ov020_021c1980(int player, int slot, int mode);

int func_ov020_021c2248(int player, int slot, int mode) {
    int id = func_ov020_021ca8b8(player, slot)->unk0;

    if (id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(player, slot)->unk8 != 0 && id != 0x12b4) {
        return 0;
    }
    if (func_ov020_021c23cc(player, slot) != 0) {
        return 0;
    }
    return func_ov020_021c1980(player, slot, mode);
}
