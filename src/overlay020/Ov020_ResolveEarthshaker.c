#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u8 pad4[0xc - 0x4];
    int unkC;
} Unk_021ca8b8;

extern Ov020_02280274 data_ov020_02280274;
extern Ov020_02282a4c data_ov020_02282a4c;
extern void func_ov020_02238d44(int player, int low, int high);
extern char *Card_GetAttributeName(int attribute);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void func_ov020_021b8a00(int player, int text);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveEarthshaker(Ov020Effect *effect) {
    char text[0x100];
    int shown, i, slot, side, attribute, mask;
    u16 reply;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        func_ov020_02238d44(effect->player, 2, 0xff);
        return 0x7f;
    case 0x7f:
        func_ov020_02238d44(1 - effect->player, 1, data_ov020_02282a4c.unk6c);
        return 0x7e;
    case 0x7e:
        reply = data_ov020_02282a4c.unk6c;
        shown = 1;
        while (!(reply & (1 << (shown - 1)))) {
            shown++;
        }
        Ov020_FormatText(text, 0x108, Card_GetAttributeName(shown));
        func_ov020_021b8a00(effect->player, (int)text);
        return 0x7d;
    case 0x7d:
        reply = data_ov020_02282a4c.unk6c;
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
