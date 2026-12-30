#include "../game/ov020_prompt.h"
#include "../game/ov020_screen.h"
#include "../game/ov020_screen_command.h"

extern int func_ov020_02255098(int command, int first, int second, int third);

int Ov020_AskForDieFaces(int text, int count) {
    return func_ov020_02255098(SCREEN_PROMPT, PROMPT_DIE, text, count);
}
