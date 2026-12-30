typedef unsigned short u16;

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
    int pad0[0x26c];
    int unk9b0;
    int pad9b4;
    int unk9b8;
} Unk_0228204c;

typedef struct {
    int unk0;
    int pad4[0x1f2];
} UnkCount;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];

int Ov020_CanActivateInspection(Ov020Effect *effect) {
    if (data_ov020_0228204c.unk9b8 != 1) {
        return 0;
    }
    if (effect->player == data_ov020_0228204c.unk9b0) {
        return 0;
    }
    return data_ov020_02281058[(1 - effect->player) & 1].unk0 != 0;
}
