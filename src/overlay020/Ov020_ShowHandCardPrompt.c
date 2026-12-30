#include "game/ov020_prompt.h"

int Ov020_ShowHandCardPrompt(int text) {
    return Ov020_StartScreenCommand(SCREEN_PROMPT, PROMPT_HAND, text, 0);
}
