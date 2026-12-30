typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int func_ov020_021c9eec(int player);
extern int Card_GetFlipKind(int id);
extern int func_ov020_021c27a8(int player, int slot);

void func_ov020_0224922c(int player) {
    int i;
    u16 id;

    for (i = 0; i < 5; i++) {
        id = Ov020_GetSlot(player, i)->unk0;
        if (id == 0) {
            continue;
        }
        if (Ov020_GetSlot(player, i)->unkC == 0) {
            if (func_ov020_021c9eec(player) == 0) {
                continue;
            }
        }
        if (Ov020_GetSlot(player, i)->unkC == 0) {
            if (Card_GetFlipKind(id) != 0) {
                continue;
            }
        }
        if (Ov020_GetSlot(player, i)->unk8 == 0) {
            continue;
        }
        if (func_ov020_021c27a8(player, i) != 0) {
            Ov020_GetSlot(player, i)->unk8 = 0;
            Ov020_GetSlot(player, i)->unkC = 1;
        }
    }
}
