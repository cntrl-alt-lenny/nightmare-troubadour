/* game/ov022_core.h: overlay 22, the wireless scenes for two consoles. */
#ifndef GAME_OV022_CORE_H_
#define GAME_OV022_CORE_H_

#include "game/named_deck.h"
#include "game/graphics_file.h"
#include "game/card_text.h"

#include "wireless_parent.h"

#define TRADE_CARD_PICTURES 0x10000

extern void Wireless_ClearReceived(void);                /* forgets what has been received */
extern int Wireless_Send(int channel, void *buffer, int size);  /* sends */
extern int Wireless_IsConnected(void);                 /* is there a connection? */
extern int Wireless_IsParent(void);                 /* is this the console that others joined? */
extern int Wireless_GetLinkLevel(void);                 /* the strength of the signal */
extern int Wireless_GetState(void);                 /* WIRELESS_... */
extern int Wireless_GetActivity(void);                 /* LINK_... */
extern void Wireless_SetActivity(int value);            /* sets it */
extern int Wireless_HasActivity(void);                 /* is it above 0? */
extern void Wireless_StartSearch(void);                /* looks for consoles */
extern ParentInfo *Wireless_GetParent(int index);
extern int Wireless_CountParents(void);                 /* how many there are */
extern int Wireless_IsBusy(void);                 /* is it changing its state? */
extern void Wireless_Search(void);                /* Wireless_StartSearch */
extern void Wireless_Close(void);                /* ends it */
extern int Wh_GetState(void);                 /* the state of the wireless part, 0: off */
/* What a console says about itself, while it waits or joins. */
extern void Wh_SetGameInfo(const void *info, int open);

struct NamedDeck;

/* The page with the text of a card, on two layers. */
struct CardTextState;

struct GraphicsFile;

/* The trade. */
extern void Ov022_LoadTradeCard(int slot, int card);

#endif /* GAME_OV022_CORE_H_ */
