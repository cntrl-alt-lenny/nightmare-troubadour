#include "game/ov020_screen_command.h"
#include "game/ov020_screen.h"
#include "game/ov020_prompt.h"

int Ov020_ShowRitualTributePrompt(int text, int level) {
    return Ov020_StartScreenCommand(SCREEN_PROMPT, PROMPT_RITUAL, text, level);
}
