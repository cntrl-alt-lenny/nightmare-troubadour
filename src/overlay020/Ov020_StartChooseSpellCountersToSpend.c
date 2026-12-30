typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int unkA30;
    int unkA34;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_GetSpellCounterCost(Ov020Effect *effect);
extern void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
extern void func_ov020_021b8a00(int player, const char *text);
extern int func_ov020_021e9b68(Ov020Effect *effect, int player, int slot);
extern void func_ov020_0222c508(int (*test)(Ov020Effect *effect, int player, int slot));
extern int func_ov020_0222c4dc(void);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_StartChooseSpellCountersToSpend(Ov020Effect *effect) {
    char buf[256];

    switch (data_ov020_02280274.unk4ac) {
    case 0:
        /* A small number in place of the format is a message number. */
        Ov020_FormatDialogNumber(buf, (const char *)0x11c, Ov020_GetSpellCounterCost(effect));
        func_ov020_021b8a00(effect->player, buf);
        effect->targets[2] = Ov020_GetSpellCounterCost(effect);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 1:
        func_ov020_0222c508(func_ov020_021e9b68);
        data_ov020_02280274.unk4ac++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc() != 0) {
            Ov020_QueueChangeCappedCounters(data_ov020_0228204c.unkA2C,
                    data_ov020_0228204c.unkA30 + data_ov020_0228204c.unkA34, -1);
            effect->targets[2]--;
            if (effect->targets[2] == 0) {
                return 1;
            }
        }
        data_ov020_02280274.unk4ac--;
        return 0;
    }
    return 0;
}
