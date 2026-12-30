#include "../game/ov020_screen.h"
#include "../game/ov020_prompt.h"

int Ov020_IsPromptBusy(void) {
    return Ov020_IsScreenCommandBusy(SCREEN_PROMPT);
}
