#ifndef GAME_OV020_PROMPT_H_
#define GAME_OV020_PROMPT_H_

int Ov020_AskForCoinChoice(int text);
int Ov020_AskForDieFaces(int text, int count);
int Ov020_AskForMonsterType(int text, int typeMask);
int Ov020_AskForPhase(int phases);
int Ov020_AskYesNo(int text);
int Ov020_IsPromptBusy(void);
int Ov020_ShowHandCardPrompt(int text);
/* Posts the prompt, unless gOv020_PlayerTypes has a value other than 0 for the player. */
void Ov020_ShowPrompt(int player, int text);
/* Opens prompt mode 11. */
int Ov020_ShowResultPrompt(void);
int Ov020_ShowRitualTributePrompt(int text, int level);

#endif /* GAME_OV020_PROMPT_H_ */
