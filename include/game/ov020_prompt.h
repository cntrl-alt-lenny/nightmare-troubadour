#ifndef GAME_OV020_PROMPT_H_
#define GAME_OV020_PROMPT_H_

#include "types.h"
#include "ov020_screen.h"

/* A prompt takes the mode, the text or message number and the options. */
#include "ov020_screen_command.h"
#include "ov020_effect.h"

int Ov020_AskForCoinChoice(int text);
int Ov020_AskForMonsterType(int text, int typeMask);
int Ov020_AskForPhase(int phases);
int Ov020_AskYesNo(int text);
int Ov020_IsPromptBusy(void);
int Ov020_ShowHandCardPrompt(int text);
/* Opens prompt mode 11. It does not wait for the result command; Ov020_RunDuelResultStep does. */
int Ov020_ShowResultPrompt(void);
int Ov020_ShowRitualTributePrompt(int text, int level);

#endif /* GAME_OV020_PROMPT_H_ */
