typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToken(int id);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int func_ov020_021c0420(int a, int b, int c);
extern void func_ov020_021d5ee8(int player, int slot, int c, int id, int opposing);
/* The callee ignores the fifth argument, but it is passed on the stack here. */
extern void func_ov020_021d5df0(int a, int b, int c, int d, int unused);

void func_ov020_021d595c(int player, int slot, u16 id, int opposing) {
    int canFaceDown = Card_IsToken(func_ov020_021ca8b8(player, slot)->id) == 0;

    if (Ov020_CountActiveCards(0x135d) != 0) {
        return;
    }
    if (Card_GetType(id) == 0x16 && func_ov020_021c0420(player, slot, opposing) != 0) {
        return;
    }
    if (canFaceDown && func_ov020_021ca8b8(player, slot)->unkC != 0) {
        if (func_ov020_021ca8b8(player, slot)->unk8 != 0) {
            func_ov020_021d5ee8(player, slot, 0, id, opposing);
        } else {
            func_ov020_021d5df0(player, slot, 1, 0, id);
        }
    } else {
        if (func_ov020_021ca8b8(player, slot)->unk8 == 0) {
            func_ov020_021d5df0(player, slot, 0, 0, id);
        }
    }
}
