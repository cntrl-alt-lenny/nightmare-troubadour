typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u8 pad4[4];
    u8 count;
    u8 pad9[0x12 - 9];
    u16 unk12_0 : 1;
    u16 unk12_1 : 1;
    u16 unk12_2 : 1;
    u16 unk12_3 : 1;
    u16 unk12_4 : 12;
    u8 phase;
    u8 unk15;
    u8 unk16;
    u8 unk17;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern int Ov020_GetCopyCardId(int copy);

void func_ov020_0224016c(int player, int copy, int choice, int option) {
    data_ov020_0227f840.player = player;
    data_ov020_0227f840.card = Ov020_GetCopyCardId(copy);
    data_ov020_0227f840.copy = copy;
    data_ov020_0227f840.unk12_2 = option;
    data_ov020_0227f840.position = 2;
    data_ov020_0227f840.unk12_1 = 0;
    data_ov020_0227f840.unk12_3 = 0;
    switch (choice) {
    case 0:
        data_ov020_0227f840.position = 1;
        break;
    case 1:
        data_ov020_0227f840.position = 0;
        break;
    case 2:
        data_ov020_0227f840.unk12_1 = 1;
        break;
    }
    data_ov020_0227f840.unk12_0 = 1;
    data_ov020_0227f840.count = 0;
    data_ov020_0227f840.phase = 0;
    data_ov020_0227f840.unk15 = 0;
    data_ov020_0227f840.unk16 = 0;
    data_ov020_0227f840.unk17 = 0;
}
