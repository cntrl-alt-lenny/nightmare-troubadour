#include "../game/ov020_screen_command.h"
#include "../game/ov020_screen.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_turn.h"

extern int func_ov020_02255320(int command, int first, int second, int third);

void Ov020_ShowPrompt(int player, Ov020Message text) {
    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        return;
    }
    func_ov020_02255320(SCREEN_PROMPT, PROMPT_MESSAGE, text, 0);
}
