#include "game/ov020_screen_command.h"
#include "game/ov020_screen.h"
#include "game/ov020_prompt.h"
#include "game/ov020_turn.h"

void Ov020_ShowPrompt(int player, int text) {
    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        return;
    }
    Ov020_StartScreenCommand(SCREEN_PROMPT, PROMPT_MESSAGE, text, 0);
}
