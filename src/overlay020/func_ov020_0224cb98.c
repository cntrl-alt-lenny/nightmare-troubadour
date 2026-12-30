typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4c8];
    u32 unk4C8;
    u32 pad4CC;
    u8 unk4D0[0x20];
} UnkState;

typedef struct {
    u32 unk0_0 : 8;
    u32 player : 1;
    u32 unk0_9 : 23;
} UnkEventDetail;

extern UnkState gOv020_Chain;
extern UnkEventDetail gOv020_Chain_EventDetails[];
extern int Ov020_AiCompareBoards(int player);

int func_ov020_0224cb98(Ov020Effect *effect) {
    u32 i;

    for (i = 0; i < gOv020_Chain.unk4C8; i++) {
        switch (gOv020_Chain.unk4D0[i]) {
        case 6:
        case 7:
        case 8:
            if (effect->player == gOv020_Chain_EventDetails[i].player) {
                return 0;
            }
            break;
        }
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
