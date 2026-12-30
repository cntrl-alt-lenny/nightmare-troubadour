typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0[20];
} FrameTable;

typedef struct {
    char pad0[0xd4];
    int unkd4;
} UnkStruct;

extern const FrameTable data_ov003_021b9a1c;
extern void *G2_GetBG2ScrPtr(void);

int func_ov003_021b7460(UnkStruct *self, int visible) {
    FrameTable table = data_ov003_021b9a1c;
    int frame = table.unk0[(u32)(self->unkd4 / 4) % 20];
    u16 *dest = (u16 *)(G2_GetBG2ScrPtr() + 0x4f6);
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
        tile = frame * 15 + 0x225;
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dest++ = tile++ | 0x5000;
            }
            dest += 0x1b;
        }
    }
    return 1;
}
