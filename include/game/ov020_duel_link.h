/* Exchange duel messages and replies between players. */
#ifndef GAME_OV020_DUEL_LINK_H_
#define GAME_OV020_DUEL_LINK_H_

#include "ov020_effect.h"

void Ov020_AdjustLinkMessageBalance(int message, int sending);
int Ov020_IsRemoteEffect(Ov020Effect *self);
int Ov020_SendDuelLinkData(void *packet, int byteCount);
void Ov020_SendLinkMessage(int message, int header, void *payload, int bytes);
void Ov020_SendShortLinkMessage(int message, int first, int second, int third);

#endif /* GAME_OV020_DUEL_LINK_H_ */
