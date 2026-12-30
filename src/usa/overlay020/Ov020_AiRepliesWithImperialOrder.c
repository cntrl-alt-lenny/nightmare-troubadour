#include "../game/ov020_ai.h"
#include "../game/ov020_ai_event.h"

extern unsigned int Card_GetType(int id);

int Ov020_AiRepliesWithImperialOrder(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Card_GetType(previous->id) != 22) {
        return 0;
    }
    return Ov020_AiRepliesToOpposingCard(effect, previous);
}
