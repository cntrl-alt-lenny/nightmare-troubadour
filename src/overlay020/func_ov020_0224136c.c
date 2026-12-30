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
extern int Ov020_CountActiveCards(int id);
extern int Ov020_GetCopyCardId(int copy);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_022414d4(void);

void func_ov020_0224136c(int player, int copy, int slot, int tributeCount, int summonFaceUp) {
    if (slot < 0) {
        return;
    }
    data_ov020_0227f840.player = player;
    data_ov020_0227f840.slot = slot;
    if (summonFaceUp != 0) {
        data_ov020_0227f840.faceUp = 1;
        data_ov020_0227f840.position = 0;
    } else {
        data_ov020_0227f840.faceUp = 0;
        data_ov020_0227f840.position = 1;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        data_ov020_0227f840.faceUp = 1;
    }
    if (tributeCount == 0) {
        data_ov020_0227f840.unk8 = 0;
    }
    data_ov020_0227f840.copy = copy;
    data_ov020_0227f840.card = Ov020_GetCopyCardId(copy);
    data_ov020_0227f840.unk12_6 = 1;
    data_ov020_0227f840.unk4 = 2;
    data_ov020_0227f840.unk6 = 0;
    if (data_ov020_0227f840.unk8 != 0) {
        data_ov020_0227f840.unk4 |= 1;
    }
    Ov020_PayChainEnergyCost(player);
    func_ov020_022414d4();
}
