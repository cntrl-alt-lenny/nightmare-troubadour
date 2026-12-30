typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);

int func_ov020_0222a1bc(void) {
    int changed = 0;
    int pass, player, slot, id, affectedPlayer;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9b0 ^ pass;
        for (slot = 5; slot < 10; slot++) {
            id = func_ov020_021ca8b8(player, slot)->unk0;
            if (id == 0x1361 && func_ov020_021ca8b8(player, slot)->unk10 != 0) {
                func_ov020_021d3e44(player, slot, 0);
                if (~((func_ov020_021ca8b8(player, slot)->unk14 >> 1) & 1) &
                        (func_ov020_021ca8b8(player, slot)->unkC &
                         ~((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1))) {
                    affectedPlayer = data_ov020_0228204c.unk9b0;
                    func_ov020_021ddc08(player, id, slot);
                    func_ov020_021dd8cc(affectedPlayer,
                            ((func_ov020_021ca8b8(player, slot)->unk10 >> (affectedPlayer * 8)) & 0xff) * 300,
                            affectedPlayer != player, 0x1361);
                    affectedPlayer ^= 1;
                    func_ov020_021dd8cc(affectedPlayer,
                            ((func_ov020_021ca8b8(player, slot)->unk10 >> (affectedPlayer * 8)) & 0xff) * 300,
                            affectedPlayer != player, 0x1361);
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
