typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b8];
    int phase;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
extern int func_ov020_021c45c8(int player, int cardId);

int Ov020_CanActivateCard7(Ov020Effect *effect) {
    if (Ov020_CountFaceUpCardsOfExcept(effect->player, effect->id, effect->slot) >= 2) {
        if (data_ov020_0228204c.phase != 0 &&
                func_ov020_021c45c8(1 - effect->player, 0x178b) != 0) {
            return 0;
        }
    }
    return 2;
}
