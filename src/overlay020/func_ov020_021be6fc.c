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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_IsTrapMonster(int player, int slot);
extern int Card_GetDefence(int id);

int func_ov020_021be6fc(int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->unk0;

    if (Ov020_IsTrapMonster(player, slot) != 0 || slot >= 5) {
        switch (id) {
        case 0x1472:
            return 1800;
        case 0x1636:
            return 3000;
        case 0x172f:
            return 500;
        case 0x1809:
            return 2000;
        }
    }
    return Card_GetDefence(id);
}
