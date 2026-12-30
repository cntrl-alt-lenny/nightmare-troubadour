#include "game/ov020_prompt.h"
#include "game/ov020_screen.h"
#include "game/ov020_screen_command.h"

int Ov020_AskForDieFaces(int text, int count) {
    return Ov020_StartScreenCommand(SCREEN_PROMPT, PROMPT_DIE, text, count);
}
