#include "game/ov020_screen_command.h"
#include "game/ov020_screen.h"
#include "game/ov020_prompt.h"

int Ov020_AskYesNo(int text) {
    return Ov020_StartScreenCommand(SCREEN_PROMPT, PROMPT_YES_NO, text, 0);
}
