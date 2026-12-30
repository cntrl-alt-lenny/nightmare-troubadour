#include "../game/ov020_screen_command.h"
#include "../game/ov020_screen.h"
#include "../game/ov020_prompt.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

int Ov020_ShowRitualTributePrompt(int text, int level) {
    return func_ov020_02255320(SCREEN_PROMPT, PROMPT_RITUAL, text, level);
}
