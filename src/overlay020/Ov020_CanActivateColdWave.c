typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int unk9B4;
    int unk9B8;
    u8 pad9BC[0x9dc - 0x9bc];
    int unk9DC;
    int unk9E0;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_CanActivateColdWave(Ov020Effect *effect) {
    if (data_ov020_0228204c.unk9B8 != 2) {
        return 0;
    }
    return ((func_ov020_021ca8b8(effect->player, 11)->unk14 >> 19) & 1) == 0;
}
