typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0[20];
} FrameTable;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char pad18[0x8];
    int unk20;
    char pad24[0x34];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

extern const FrameTable data_02069ca4;
extern CardText gCardText;
extern u16 *Layer_GetMap(int layer);

void func_02028780(int visible) {
    FrameTable table = data_02069ca4;
    int frame = table.unk0[(u32)(gCardText.unk58 / 4) % 20];
    u16 *dest = Layer_GetMap(gCardText.unk5C) + 0x27b;
    int y;
    int x;
    int tile;

    if (visible == 0 || frame < 0) {
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dest++ = 0;
            }
            dest += 0x1b;
        }
    } else {
        tile = frame * 15 + 0x238;
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dest++ = tile++ | 0xd000;
            }
            dest += 0x1b;
        }
    }
}
