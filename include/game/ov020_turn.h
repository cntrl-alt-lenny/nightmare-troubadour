#ifndef GAME_OV020_TURN_H_
#define GAME_OV020_TURN_H_

#include "ov020_duel_info.h"
#include "ov020_turn_view.h"

#define TURN data_ov020_0228204c

#include "ov020_player_types.h"
#define DUEL_INFO gOv020_DuelInfo
#define PLAYER_TYPE gOv020_PlayerTypes

enum { COMPUTER_PLAYER = 1, REMOTE_PLAYER = 2 };

void Ov020_ChooseAreaAction(int unused, int player, int area);
void Ov020_ConfirmSurrender(void);
void Ov020_EnterPhase(int phase);
int Ov020_RunShowOtherDeckRequest(int player);
int Ov020_RunTurnStep(void);

#endif /* GAME_OV020_TURN_H_ */
