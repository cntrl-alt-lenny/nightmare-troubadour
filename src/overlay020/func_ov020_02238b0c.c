typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 unk2_0 : 15;
    u16 unk2_15 : 1;
    u16 unk4_0 : 1;
    u16 unk4_1 : 15;
    u8 pad6[0x12];
} Ov020Effect;

typedef struct {
    u8 pad0[0x33d];
    u8 unk33d;
    u8 unk33e;
    u8 unk33f;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
    u8 pad488[0x4ac - 0x488];
    int unk4ac;
    int unk4b0;
    int unk4b4;
} UnkState;

extern Unk_0227ff30 data_ov020_0227ff30;
extern Ov020Effect data_ov020_02280234;
extern Ov020Effect data_ov020_0228024c;
extern UnkState data_ov020_02280274;
extern int func_ov020_0222b748(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

int func_ov020_02238b0c(void) {
    Ov020Effect *effect = &data_ov020_02280234;
    Ov020Effect *previous = &data_ov020_0228024c;
    int result;

    if (previous->id == 0) {
        previous = 0;
    }
    switch (data_ov020_0227ff30.unk33d) {
    case 0:
        data_ov020_02280274.unk4ac = 0;
        data_ov020_02280274.unk4b4 = 0;
        data_ov020_0227ff30.unk33d++;
    case 1:
        data_ov020_02280274.unk484 = effect;
        result = func_ov020_0222b748(effect, previous);
        if (result != 0) {
            effect->unk2_15 = result > 0 ? 1 : 0;
            data_ov020_0227ff30.unk33d++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x1c, -1, effect, sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
