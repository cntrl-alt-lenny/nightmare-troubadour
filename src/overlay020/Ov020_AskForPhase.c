#include "game/ov020_prompt.h"

int Ov020_AskForPhase(int phases) {
    return Ov020_StartScreenCommand(SCREEN_PROMPT, PROMPT_PHASE, 0xe7, phases);
}
