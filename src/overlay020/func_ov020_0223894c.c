typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u8 pad2[0x16];
} Ov020Effect;

typedef struct {
    u8 pad0[0x40];
    u16 unk40;
} Unk_02280230;

typedef struct {
    u8 pad0[0x33f];
    u8 unk33f;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
    u8 pad488[0x4a0 - 0x488];
    int unk4a0;
    int unk4a4;
} UnkState;

extern Unk_02280230 data_ov020_02280230;
extern Unk_0227ff30 data_ov020_0227ff30;
extern Ov020Effect data_ov020_02280234;
extern Ov020Effect data_ov020_0228024c;
extern UnkState data_ov020_02280274;
extern int func_ov020_0222b630(Ov020Effect *effect, Ov020Effect *previous);
extern void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);

int func_ov020_0223894c(void) {
    int count = data_ov020_02280230.unk40;
    Ov020Effect *effect = &data_ov020_02280234;
    Ov020Effect *previous = count != 0 ? &data_ov020_0228024c : 0;

    switch (data_ov020_0227ff30.unk33f) {
    case 0:
        data_ov020_02280274.unk4a0 = 0x80;
        data_ov020_02280274.unk4a4 = 0;
        data_ov020_0227ff30.unk33f++;
    case 1:
        data_ov020_02280274.unk484 = effect;
        data_ov020_02280274.unk4a0 = func_ov020_0222b630(effect, previous);
        if (data_ov020_02280274.unk4a0 == 0) {
            data_ov020_0227ff30.unk33f++;
        }
        return 0;
    case 2:
        Ov020_SendLinkMessage(0x18, -1, effect, (count + 1) * sizeof(Ov020Effect));
        return 1;
    }
    return 1;
}
