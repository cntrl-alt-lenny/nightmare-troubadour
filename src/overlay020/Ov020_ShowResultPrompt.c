#include "game/ov020_screen_command.h"
#include "game/ov020_screen.h"
#include "game/ov020_prompt.h"

int Ov020_ShowResultPrompt(void) {
    return Ov020_StartScreenCommand(SCREEN_PROMPT, PROMPT_RESULT, 0, 0);
}
