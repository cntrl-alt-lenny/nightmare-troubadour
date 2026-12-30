typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Ov020_CountMonsters(int player);
extern void func_ov020_02238d8c(int player, int effectId);
extern const char *func_ov020_021ed0c0(int id, int index);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, const char *text);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void func_ov020_02238dfc(int player, int effectId, int value);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDarkCoffin(Ov020Effect *effect) {
    char text[0x100];

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (data_ov020_02281058[(1 - effect->player) & 1].unk0 != 0 ||
                Ov020_CountMonsters(1 - effect->player) != 0) {
            func_ov020_02238d8c(1 - effect->player, effect->id);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov020_FormatText(text, 0x108, func_ov020_021ed0c0(effect->id, data_ov020_02282a4c.unk6c));
        func_ov020_021b8a00(effect->player, text);
        return 0x7e;
    case 0x7e:
        switch (data_ov020_02282a4c.unk6c) {
        case 0:
            Ov020_RequestRandomDiscard(1 - effect->player, 1, 1);
            return 0;
        case 1:
            func_ov020_02238dfc(1 - effect->player, effect->id, 0);
            break;
        }
        return 0x7d;
    case 0x7d: {
        int target = data_ov020_02282a4c.unk6c;

        Ov020_DestroySlot(effect, target & 0xff, (target >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}
