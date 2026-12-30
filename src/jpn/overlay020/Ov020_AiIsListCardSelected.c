#include "../game/ov020_ai_targets.h"
#include "../game/ov020_list_actions.h"

int Ov020_AiIsListCardSelected(int index) {
    return Ov020_GetListSelectionOrder(index) > 0;
}
