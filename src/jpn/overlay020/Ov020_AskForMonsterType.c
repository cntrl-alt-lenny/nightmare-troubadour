#include "../game/ov020_screen_command.h"
#include "../game/ov020_screen.h"
#include "../game/ov020_prompt.h"

extern int func_ov020_02255098(int command, int first, int second, int third);

int Ov020_AskForMonsterType(int text, int typeMask) {
    return func_ov020_02255098(SCREEN_PROMPT, PROMPT_TYPE, text, typeMask);
}
