typedef unsigned char u8;
typedef unsigned int u32;

typedef struct G3dModel G3dModel;

typedef struct {
    u8 pad0[0x490];
    u8 unk490;
    u8 pad491[3];
    u32 unk494_0 : 13;
    u32 unk494_13 : 5;
} Ov015State;

typedef struct {
    u8 pad0[0xaf0];
    G3dModel *unkAF0[0x20];
    u8 padB70[0x490];
    Ov015State unk1000;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);

void func_ov015_02262528(void) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int lights;
    u32 i = 0;

    if (data_ov015_0226b4a8.unk494_13 == 0) {
        return;
    }
    do {
        switch (i) {
        case 0:
            lights = 8;
            break;
        case 0x12:
            lights = 6;
            break;
        default:
            lights = 7;
            break;
        }
        G3d_SetAllLightMasks(work->unkAF0[i], lights);
        i++;
    } while (i < work->unk1000.unk494_13);
}
