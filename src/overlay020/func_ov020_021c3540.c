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

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern u32 Card_GetAttribute(int id);

int func_ov020_021c3540(int summoner, int id, int player, int slot) {
    if (((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1) == 0) {
        if (player == summoner || Ov020_GetSlot(player, slot)->unkC != 0) {
            switch (Ov020_GetSlot(player, slot)->unk0) {
            case 0x1521:
            case 0x1798:
            case 0x17e8:
            case 0x17e9:
            case 0x1873:
            case 0x1874:
                return Card_GetAttribute(id) ==
                        Card_GetAttribute(Ov020_GetSlot(player, slot)->unk0);
            }
        }
    }
    return 0;
}
