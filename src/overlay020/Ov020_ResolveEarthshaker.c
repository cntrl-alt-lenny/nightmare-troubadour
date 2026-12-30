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
    u16 unk4_0 : 2;
    u16 negated : 1;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4A0;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u8 pad4[0xc - 0x4];
    int unkC;
} Unk_021ca8b8;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern void func_ov020_02238d44(int player, int low, int high);
extern char *Card_GetAttributeName(int attribute);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, const char *text);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveEarthshaker(Ov020Effect *effect) {
    char text[0x100];
    int shown, i, slot, side, attribute, mask;
    u16 reply;

    if (effect->negated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4A0) {
    case 0x80:
        func_ov020_02238d44(effect->player, 2, 0xff);
        return 0x7f;
    case 0x7f:
        func_ov020_02238d44(1 - effect->player, 1, data_ov020_02282a4c.unk6C);
        return 0x7e;
    case 0x7e:
        reply = data_ov020_02282a4c.unk6C;
        shown = 1;
        while (!(reply & (1 << (shown - 1)))) {
            shown++;
        }
        Ov020_FormatText(text, 0x108, Card_GetAttributeName(shown));
        func_ov020_021b8a00(effect->player, text);
        return 0x7d;
    case 0x7d:
        reply = data_ov020_02282a4c.unk6C;
        attribute = 1;
        mask = 0;
        while (!(reply & (1 << (attribute - 1)))) {
            attribute++;
        }
        for (i = 0; i < 2; i++) {
            if (i != 0) {
                side = effect->player;
            } else {
                side = 1 - effect->player;
            }
            for (slot = 0; slot < 5; slot++) {
                if (func_ov020_021ca8b8(side, slot)->id != 0 &&
                        func_ov020_021ca8b8(side, slot)->unkC != 0) {
                    if (attribute == func_ov020_021c6474(side, slot)) {
                        mask |= 1 << (side * 16 + slot);
                    }
                }
            }
        }
        Ov020_DestroySlots(effect, mask);
        return 0;
    }
    return 0;
}
