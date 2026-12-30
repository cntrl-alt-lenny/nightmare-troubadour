#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern Unk_02282a4c data_ov020_02282a4c;
extern void func_ov020_02238d44(int player, int low, int high);
extern char *Card_GetAttributeName(int attribute);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_021c6474(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveEarthshaker(Ov020Effect *effect) {
    char text[0x100];
    int shown, i, slot, side, attribute, mask;
    u16 reply;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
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
        Ov020_ShowPrompt(effect->player, (int)text);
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
                if (Ov020_GetSlot(side, slot)->card.id != 0 &&
                        Ov020_GetSlot(side, slot)->faceUp != 0) {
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
