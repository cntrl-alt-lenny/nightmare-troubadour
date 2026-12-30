typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
    u8 pad9b4[4];
    u32 unk9b8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountFaceUpCardsOf(int player, int id);

int Ov020_CanActivateWithAllFiveDarkScorpions(Ov020Effect *effect) {
    if (data_ov020_0228204c.unk9b0 != effect->player) {
        return 0;
    }
    if (data_ov020_0228204c.unk9b8 > 3) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1532) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x161e) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1656) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1685) == 0) {
        return 0;
    }
    return Ov020_CountFaceUpCardsOf(effect->player, 0x1686) != 0 ? 2 : 0;
}
