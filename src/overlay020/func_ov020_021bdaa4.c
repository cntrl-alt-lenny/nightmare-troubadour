typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202a7f8(int id);
extern int Ov020_GetEquippedSlot(int player, int slot);

int func_ov020_021bdaa4(int player, int slot) {
    if (func_0202a7f8(func_ov020_021ca8b8(player, slot)->unk0) != 0) {
        if (func_ov020_021ca8b8(player, slot)->unk0 == 0x14ac) {
            if (slot > 4) {
                return 0;
            }
            if (Ov020_GetEquippedSlot(player, slot) == 0xffff) {
                return 0;
            }
        }
        return func_ov020_021ca8b8(player, slot)->unk10;
    }
    return 0;
}
