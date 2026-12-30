typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x148];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa0c];
    int selectedCopy;
    u8 pada10[0x18];
    int unka28;
    int unka2c;
} Unk_0228204c;

extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_022467ac(int player, int copy);
extern int func_ov020_021c9f7c(int player);
extern int func_ov020_02246904(int player, int id, int mode, int chosen, u16 *tributes);
extern int func_ov020_022560d0(int player, int slot);
extern void func_ov020_0224124c(int player, int slot);
extern int func_ov020_02240124(int choice, int special, int option);

int func_ov020_02255f60(int player, int handIndex, int setMonster) {
    u16 tributes[4];
    int id;
    int i;
    int tributeCount;
    int tribute;
    int slot;

    id = data_ov020_0228104c[player & 1].hand[handIndex].id;
    tributeCount = func_ov020_022467ac(player,
            data_ov020_0228104c[player & 1].hand[handIndex].copyLow +
                    data_ov020_0228104c[player & 1].hand[handIndex].copyHigh * 2);
    if (func_ov020_021c9f7c(player) == 0) {
        setMonster = 1;
    }
    for (i = 0; i < tributeCount; i++) {
        tribute = func_ov020_02246904(player, id, 0, i, tributes);
        if (tribute == -1) {
            return -1;
        }
        if (player == (u8)tribute) {
            slot = ((u16)tribute >> 8) & 0xff;
            if (func_ov020_022560d0(player, slot) != 0) {
                func_ov020_0224124c(player, slot);
                return 0;
            }
        }
        tributes[i] = tribute;
    }
    data_ov020_0228204c.unka28 = player;
    data_ov020_0228204c.unka2c = player;
    data_ov020_0228204c.selectedCopy = data_ov020_0228104c[player & 1].hand[handIndex].copyLow +
            data_ov020_0228104c[player & 1].hand[handIndex].copyHigh * 2;
    func_ov020_02240124(setMonster == 0, 0, 1);
    return 1;
}
