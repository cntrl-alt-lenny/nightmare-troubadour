typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021bfe00(int player, int slot, int cardId);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int func_ov020_021bc568(int player, int slot, int targetPlayer, int targetSlot);

int Ov020_FitsSlotTailorOfTheFickle(void *effect, int player, int slot) {
    int i;
    int j;
    int link;
    int id;

    if (slot < 5 || slot > 10) {
        return 0;
    }
    id = func_ov020_021ca8b8(player, slot)->id;
    if (id == 0) {
        return 0;
    }
    if (func_ov020_021bfe00(player, slot, id) == 0) {
        return 0;
    }
    link = Ov020_GetEquippedSlot(player, slot);
    if (link != 0xffff) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                if (link != (u16)((u8)i | ((u8)j << 8)) && func_ov020_021c0274(i, j) != 0 &&
                        func_ov020_021bc568(player, slot, i, j) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
