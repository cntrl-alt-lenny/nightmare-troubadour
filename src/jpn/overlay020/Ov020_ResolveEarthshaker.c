#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_player.h"
#include "../game/ov020_request_values.h"

extern void func_ov020_0223695c(int player, int low, int high);
extern char *Card_GetAttributeName(int attribute);
extern void Ov020_FormatText(char *destination, int format, const char *replacement);
extern int func_ov020_021c4274(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveEarthshaker(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    char text[0x100];
    int shown, i, slot, side, attribute, mask;
    u16 reply;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        func_ov020_0223695c(effect->player, 2, 0xff);
        return 0x7f;
    case 0x7f:
        func_ov020_0223695c(1 - effect->player, 1, data_ov020_022803cc.replyValues[0]);
        return 0x7e;
    case 0x7e:
        reply = data_ov020_022803cc.replyValues[0];
        shown = 1;
        while (!(reply & (1 << (shown - 1)))) {
            shown++;
        }
        Ov020_FormatText(text, 0x108, Card_GetAttributeName(shown));
        Ov020_ShowPrompt(effect->player, Ov020_TextMessage(text));
        return 0x7d;
    case 0x7d:
        reply = data_ov020_022803cc.replyValues[0];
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
                    if (attribute == func_ov020_021c4274(side, slot)) {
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
