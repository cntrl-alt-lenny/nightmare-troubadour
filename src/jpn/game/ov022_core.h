/* game/ov022_core.h: overlay 22, the wireless scenes for two consoles. */
#ifndef GAME_OV022_CORE_H_
#define GAME_OV022_CORE_H_

#include "../game/named_deck.h"
#include "../game/graphics_file.h"
#include "../game/card_text.h"

#include "game/wireless_parent.h"

#define TRADE_CARD_PICTURES 0x10000

/* The state of all three scenes. The size is known from the three functions that clear it with one
 * call; some screens use a word for something of their own. */
typedef struct {
    char unk00[0x609c];
} ConnectScene;                     /* 0x609c bytes */

/* The original reaches these two as words of the whole scene, and with the members a loop compiles
 * differently. */
#define SCENE_WORD(member) ((u32)&((ConnectScene *)0)->member / 4)
#define CARD_COUNT(scene, player) ((int *)(scene))[(player) + SCENE_WORD(cardCount)]

typedef struct {
    char unk00[0x1c];
} Dialog;                           /* 0x1c bytes */

/* The player's record as it is sent. */
typedef struct {
    char unk00[0x56];
} PlayerPacket;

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

#include "game/types.h"
struct NamedDeck;

/* The page with the text of a card, on two layers. */
struct CardTextState;

struct GraphicsFile;

/* The trade. */
extern void Ov022_LoadTradeCard(int slot, int card);

#endif /* GAME_OV022_CORE_H_ */
