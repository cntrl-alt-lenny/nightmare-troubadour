typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa4c];
    int unkA4C;
    int unkA50;
    int unkA54;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5e];
    u16 unk5E;
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count) {
    if (data_ov020_0228204c.unkA4C != 0 && data_ov020_0228204c.unkA50 == player
        && data_ov020_0228204c.unkA54 == 3) {
        data_ov020_02282a4c.unk5E += count;
        return;
    }
    Ov020_StartPlayerRequest(player, 3, (u16)opposingEffect, (u16)count);
}
