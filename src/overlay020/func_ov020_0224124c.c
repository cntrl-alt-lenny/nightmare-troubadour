typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9[9];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 4;
    u16 unk12_6 : 3;
    u16 unk12_9 : 7;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsToon(int id);
extern void func_ov020_022414d4(void);

void func_ov020_0224124c(int player, int slot) {
    data_ov020_0227f840.player = player;
    data_ov020_0227f840.slot = slot;
    data_ov020_0227f840.faceUp = 1;
    data_ov020_0227f840.position = 0;
    data_ov020_0227f840.unk8 = 0;
    data_ov020_0227f840.copy = func_ov020_021ca8b8(player, slot)->copyHigh * 2
        + func_ov020_021ca8b8(player, slot)->copyLow;
    data_ov020_0227f840.card = func_ov020_021ca8b8(player, slot)->id;
    data_ov020_0227f840.unk12_6 = 2;
    data_ov020_0227f840.unk4 = 2;
    if (Card_IsToon(func_ov020_021ca8b8(player, slot)->id)) {
        data_ov020_0227f840.unk4 = 4;
    }
    data_ov020_0227f840.unk6 = 0;
    func_ov020_022414d4();
}
