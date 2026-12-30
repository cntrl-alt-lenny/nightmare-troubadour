/* game/ov022_core.h: overlay 22, the scenes of the game that connect two consoles.
 *
 * The wireless scene lists the consoles nearby. When two have agreed, both get a menu: a duel, a
 * match, a trade of cards, or a deck recipe to send. The Wi-Fi scene connects to Nintendo's service
 * with a task of its own (ov022_wifi_task.h), and then finds an opponent or calls a friend. A third
 * scene runs Nintendo's program for the Wi-Fi settings, the rest of this overlay.
 *
 * The main engine has the upper screen, the sub engine the lower one, which is touched. The files
 * are in /WiFi ("ue" upper, "sita" lower, "ita" panel, "musen" wireless), /Common and
 * /Duel2D/MOBJ. "NT" in a name is "Nightmare Troubadour", the game before this one: it can only
 * trade cards with this game. */
#ifndef GAME_OV022_CORE_H_
#define GAME_OV022_CORE_H_

#include "game/story_events.h"
#include "game/scene.h"
#include "game/touch.h"
#include "game/save_io.h"
#include "game/vram_reset.h"
#include "game/link_packets.h"
#include "game/text.h"
#include "game/graphics_file.h"
#include "game/file_io.h"
#include "game/cell_animation.h"
#include "game/card_text.h"
#include "game/card_stats.h"

#include "game/card_files.h"
#include "friend.h"
#include "ov000_curve.h"
#include "scene2d.h"
#include <nitro/dwc_friend.h>
#include <nitro/os_cache.h>

enum { PLAYER_SELF, PLAYER_OPPONENT, PLAYERS };

/* A loaded set of sprites. */
typedef struct SpriteSheet {
    int paletteSlot;
    int pictureOffset;
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprites[32];     /* 0x10 */
    void *files[2];                 /* 0x90 */
} SpriteSheet;                      /* 0x98 bytes */

/* One row of a list. */
enum {
    ROW_EMPTY,
    ROW_OLD_GAME,                   /* a console with "Nightmare Troubadour" */
    ROW_STANDBY,
    ROW_BUSY,                       /* being asked, or in a duel */
    ROW_SELF = 5,                   /* this console, while it waits */
    ROW_FREE,
    ROW_FIRST_CARD = 4000           /* from here on: a card that somebody gives away */
};
#include "wireless_parent.h"
#define LIST_ROWS 5                 /* kept in memory: the rows on the screen */
#define MAX_ROWS 32
#define ROW_HEIGHT 48

/* The settings of a search for an opponent. */
enum { SEARCH_DUEL_TYPE, SEARCH_WORLD, SEARCH_LEVEL, SEARCH_LIMIT, SEARCH_SETTINGS };

/* Scene.screen. The first screens differ in the two scenes; from SCREEN_DUEL on the number says
 * where the player goes after the scene. */
enum {
    SCREEN_LIST,                    /* consoles or friends */
    SCREEN_MENU,                    /* what to do with the other console; Wi-Fi: how to search */
    SCREEN_FRIEND_MENU,             /* Wi-Fi: what to do with a friend */
    SCREEN_TRADE,
    SCREEN_NEW_CARD,                /* somebody gave a card away */
    SCREEN_DUEL,
    SCREEN_NEXT_DUEL,               /* of a match */
    SCREEN_TRUNK,                   /* chooses the cards to trade */
    SCREEN_RECIPE,
    SCREEN_DECK,                    /* deck construction */
    SCREEN_NAME,                    /* the service refused the player's name */
    SCREEN_LEAVE
};

/* What the two consoles do. The scenes after this one keep it in Wireless_GetActivity. */
enum {
    LINK_NOTHING, LINK_DUEL, LINK_MATCH,
    LINK_TRADE,     /* Also set when leaving Wi-Fi for deck construction. */
    LINK_SEND_RECIPE, LINK_RECEIVE_RECIPE,
    LINK_NEW_NAME
};

/* Scene.step. The wireless list: */
enum { STEP_RESTART, STEP_LOOK, STEP_WAIT, STEP_REQUEST };
/* the menus: */
enum {
    STEP_MENU_START = 4, STEP_MENU,
    STEP_DUEL_START = 7, STEP_DUEL_SENT,
    STEP_NEXT_DUEL_START, STEP_NEXT_DUEL_SENT,
    STEP_RECIPE = 18, STEP_RECIPE_CHOSEN, STEP_RECIPE_WAIT, STEP_RECIPE_RECEIVED = 22
};
/* the trade: */
enum { STEP_TRADE = 14, STEP_TRADE_AGREE, STEP_TRADE_PAID, STEP_TRADE_START };
enum { STEP_NEW_CARD = 23 };
/* a friend's menu has the first two of the other menu, and: */
enum { STEP_FRIEND_NEXT_DUEL = 2 };
/* and the search over Wi-Fi: */
enum {
    STEP_SEARCH_OFF, STEP_SEARCH_WAIT, STEP_SEARCH_COMING, STEP_SEARCH_MENU, STEP_SEARCH_GOING,
    STEP_SEARCH_TO_SETTINGS, STEP_SEARCH_SETTINGS
};

/* The rows of the menu, and of the friend's menu. */
enum { MENU_DUEL, MENU_MATCH, MENU_TRADE, MENU_SEND_RECIPE, MENU_RECEIVE_RECIPE };
#define FRIEND_MENU_ROWS 2
#define FRIEND_MENU_TOP 88
#define FRIEND_MENU_ROW_HEIGHT 26
#define NO_CHOICE 0xffff            /* in PACKET_DECIDED: the other player leaves */

/* Scene.chosen in the Wi-Fi scene's menu; -1: the player leaves */
enum { SEARCH_MENU_SEARCH = 1, SEARCH_MENU_FRIEND, SEARCH_MENU_DECK };

/* That menu, on the screen, and where its texts are. */
#define SEARCH_ROWS 3
#define SEARCH_TOP 7
#define SEARCH_ROW_HEIGHT 52
#define SEARCH_TEXT_PICTURES 0xc80

/* SharedState.duelResult */
enum { DUEL_WON = 1, DUEL_LOST, DUEL_DRAWN };

/* More sound effects. */
enum { SOUND_OPPONENT_MOVES = 0x48, SOUND_CONNECTED = 0x54 };

/* Scene.answer */
enum { ANSWER_NONE, ANSWER_YES, ANSWER_NO };

/* Scene.cursorRow in the trade */
enum { TRADE_ROW_THEIRS, TRADE_ROW_OWN, TRADE_ROW_BUTTON, TRADE_ROW_BUTTON_2 };

#define TRADE_CARDS 10
#define TRADE_CARD_PICTURES 0x10000
#define DECISION_FRAMES 30          /* a choice of both players stands that long before it counts */
#define TRADE_FRAMES 128            /* the two cards change places */
#define TRADE_END_FRAMES 192

/* Texts of the game, for GameText_Get. "+" means that a number follows from here on. */
enum {
    TEXT_YES = 29,
    TEXT_NO,
    TEXT_OK,
    TEXT_CANCEL,
    TEXT_TRANSMITTING = 212,
    TEXT_CONNECTING,
    TEXT_DISCONNECTED,
    TEXT_CARDS_RECEIVED = 216,      /* "You got %d copie(s) of "%s"." */
    TEXT_REQUEST,                   /* "has sent request.", then "Accept request?" */
    TEXT_STATUS = 219,              /* + STATUS_... */
    TEXT_WAITING_FOR_OPPONENT = 222,
    TEXT_WAITING_FOR_RESPONSE,
    TEXT_DUEL_SETTINGS,
    TEXT_SELECT_ACTION,
    TEXT_MENU,                      /* + MENU_... */
    TEXT_RECIPE = 229,              /* + 0 send, 1 receive */
    TEXT_SAVING = 232,
    TEXT_PLEASE_WAIT,
    TEXT_OPPONENT_CHOOSES,          /* "Opponent selecting menu..." */
    TEXT_CHOSEN,                    /* "Selection complete." */
    TEXT_OLD_GAME = 256,            /* "Link to "Nightmare Troubadour"" */
    TEXT_OLD_GAME_HELP,
    TEXT_CARD_PRICE = 449,          /* asks if the player pays */
    TEXT_CARD_TOO_EXPENSIVE,
    TEXT_LIST = 950,                /* + 0: "Wait for opponent" or "Look for opponent" */
    TEXT_ROW = 952,                 /* + 0: what the console of a row offers */
    TEXT_REQUEST_BUTTONS = 955,     /* "Accept", "Refuse" */
    TEXT_FROM_TRUNK = 958,          /* "Select from the Trunk" */
    TEXT_AGREE_TO_TRADE = 963,      /* "Agree to the trade?" */
    TEXT_CONNECTION = 970,          /* + 0 wireless, 1 Wi-Fi */
    TEXT_SEARCH_MENU = 964,         /* + 0: its three rows */
    TEXT_SEARCH_SETTINGS = 980,     /* + SEARCH_..., and then the button */
    TEXT_DUEL_TYPES = 985,          /* + the setting; the same below */
    TEXT_WORLDS = 987,              /* + SharedState.version */
    TEXT_WHOLE_WORLD = 990,
    TEXT_LEVELS,
    TEXT_LIMITS = 993,
    TEXT_WIFI = 1601,               /* + WIFI_TEXT_..., the texts that every game has */
    TEXT_COMMUNICATION_ERROR = 1613,
    TEXT_NEW_FRIEND_CODE = 1641,
    TEXT_UPDATING_FRIENDS,          /* "Transmitting... Please wait." */
    TEXT_NO_FRIENDS,
    TEXT_SEARCHING,
    TEXT_CONNECTING_TO_FRIEND,
    TEXT_CANCELLED,                 /* "You cancelled." */
    TEXT_FRIEND_NOT_CONNECTED = 1650,
    TEXT_FRIEND_HAS_TOO_MANY,       /* connections */
    TEXT_ERROR,
    TEXT_FATAL_ERROR,               /* tells the player to turn the power off */
    TEXT_SCHOOL_LEVEL = 1734,
    TEXT_WIFI_LEVEL
};
/* "You can select from the Trunk.", and in the opponent's row "Select the card you want." */
#define TRADE_HELP_TEXT(row) (((row) ? 9 : 12) + TEXT_LIST)
/* Scene.status in the lists */
enum { STATUS_NONE, STATUS_SEARCHING, STATUS_SELECT, STATUS_WAITING, STATUS_ASKED };

/* The state of all three scenes. The size is known from the three functions that clear it with one
 * call; some screens use a word for something of their own. */
typedef struct {
    int frame;
    CardFiles cardData;               /* 0x0004: for CardData_SetWork */
    int isWifi;                     /* 0x0040 */
    int isOldGame;                  /* the other console has "Nightmare Troubadour" */
    int nextScreen;                 /* 0x0048 */
    int screen;
    int lastScreen;                 /* 0x0050 */
    int step;                       /* 0x0054 */
    int transition;                 /* 0x0058: frames, or a distance */
    int fade;                       /* 0x005c: 16 is black */
    int isCursorHidden;             /* 0x0060: the stylus is beside the rows */
    int isLeaving;                  /* 0x0064: the player ended it, no message is necessary */
    int panelSlide[PLAYERS];        /* 0x0068: 0 to 256, below 0 it goes away */
    int retryTimer;                 /* 0x0070 */
    int isOpponentKnown;            /* 0x0074: name and looks have come */
    int answer;                     /* 0x0078: ANSWER_...; Wi-Fi: the decks have come */
    int unk7c;
    int unk80;
    int status;                     /* 0x0084: the line on the upper screen */
    int chosen;                     /* 0x0088: the row, or what was chosen in the menu */
    int slide;                      /* 0x008c: of the list, to 512 while this console waits */
    int cursor;                     /* 0x0090: a row; -1 is the button above the list */
    int requestFrames;              /* 0x0094: the window with a request opens */
    int rows;                       /* 0x0098 */
    int pressed;                    /* 0x009c: the main button; -1 and 1: arrows */
    int isReturnPressed;            /* 0x00a0 */
    int scroll;                     /* 0x00a4: pixels */
    int pressedRow;                 /* 0x00a8 */
    int lastPressedRow;
    int requestPressed;             /* 0x00b0: 1 accept, 2 refuse */
    int unkb4;
    ListRow list[LIST_ROWS];        /* 0x00b8 */
    ListRow drawn[LIST_ROWS];       /* 0x0158: what is on the screen now */
    Ov000Curve scrollBar;           /* 0x01f8 */
    int isRowOldGame[LIST_ROWS];    /* 0x020c */
    int isOpponentReady;            /* 0x0220: the menu is open there */
    int decided;                    /* 0x0224: frames since the player decided, 0: not yet */
    int opponentDecided;            /* 0x0228: the same */
    int choice;                     /* 0x022c: MENU_... */
    int opponentChoice;
    int isChoicePressed;            /* 0x0234 */
    int canReceiveRecipe;           /* 0x0238: the last row says "Receive Recipe" */
    char pad23c[0x399c];
    int unk3bd8;
    char pad3bdc[0x30];
    int cardCount[PLAYERS];         /* 0x3c0c: for the trade */
    int cards[PLAYERS][TRADE_CARDS];            /* 0x3c14 */
    int selectedCard[PLAYERS];      /* 0x3c64 */
    int hasSelected[PLAYERS];       /* 0x3c6c: frames since then: the player chose a card there */
    int hasAgreed[PLAYERS];         /* 0x3c74: the same */
    int isOpponentInTrunk;          /* 0x3c7c */
    int cursorColumn;               /* 0x3c80 */
    int cursorRow;                  /* 0x3c84: TRADE_ROW_... */
    int unk3c88;
    int pressedPart;                /* 0x3c8c: the sign for the next page; a button at the edge */
    int isWaiting;                  /* 0x3c90: the player lets friends come */
    int settings[SEARCH_SETTINGS];  /* 0x3c94 */
    union {
        int textWidths[10];         /* 0x3ca4 */
        struct {
            int searchTextWidths[9];
            int hasForbiddenCard;   /* 0x3cc8: SEARCH_LIMIT cannot be changed */
        };
    };
    int needsNewName;               /* 0x3ccc */
    int friendsChanged;             /* 0x3cd0: they have to be saved */
    Friend opponent;                /* 0x3cd4 */
    Friend friends[MAX_FRIENDS];    /* 0x3d28 */
    u16 panelMap[6][MAP_COLUMNS];   /* 0x50d8: of a row */
    u16 windowMap[2][0x80];         /* 0x5258: of the request; two animations in the trade */
    char pad5458[0x80];
    u16 upperMap[0x500];            /* 0x54d8: of the pictures on the upper screen */
    u16 cursorPalette[16];          /* 0x5ed8 */
    SpriteSheet upperSprites;       /* 0x5ef8 */
    SpriteSheet sprites;            /* 0x5f90 */
    Allocator allocator;            /* 0x6028: for the 3D library */
    void *cardModelFiles[3];        /* 0x6038 */
    void *cardModel;                /* 0x6044 */
    char cardObject[0x54];          /* 0x6048: state used to draw the card */
} ConnectScene;                     /* 0x609c bytes */

/* The original reaches these two as words of the whole scene, and with the members a loop compiles
 * differently. */
#define SCENE_WORD(member) ((u32)&((ConnectScene *)0)->member / 4)
#define CARD_COUNT(scene, player) ((int *)(scene))[(player) + SCENE_WORD(cardCount)]
#define TRADE_CARD(scene, player, index) \
    ((int *)((int (*)[TRADE_CARDS])(scene) + (player)) + (u32)(index) + SCENE_WORD(cards))

/* A window that comes down over the lower screen: the text is on BG0, the frame on BG1. */
enum { DIALOG_CLOSED, DIALOG_COMING, DIALOG_OPEN, DIALOG_GOING };
/* The buttons. DIALOG_AT_ONCE has none, and the window is there without a movement. */
enum { DIALOG_NO_BUTTON, DIALOG_AT_ONCE, DIALOG_OK, DIALOG_CANCEL, DIALOG_YES_NO };
#define DIALOG_BUTTONS 0xf
#define DIALOG_SECOND_LOOK 0x10     /* a flag beside the buttons: the other pair of pictures */
enum { CHOICE_YES, CHOICE_NO };
typedef struct {
    int state;
    int isTouched;                  /* a button is */
    int choice;                     /* CHOICE_... */
    int height;                     /* pixels */
    int buttonY;
    int timer;
    int flags;
} Dialog;                           /* 0x1c bytes */
#define DIALOG_STEPS 8
#define DIALOG_FRAME_TILES 0x4020
#define DIALOG_BUTTON_WIDTH 56
#define DIALOG_WIDE_BUTTON_WIDTH 76             /* "Cancel" in the longer languages */
#define SCREEN_HEIGHT 192

/* The first halfword of a packet. */
enum {
    PACKET_PLAYER,                  /* name, looks and friend code; asks for a connection */
    PACKET_ACCEPT,                  /* the same, from the console that was asked */
    PACKET_READY,                   /* the menu is open */
    PACKET_CHOICE,                  /* the cursor is on this row of the menu */
    PACKET_DECIDED,
    PACKET_DECK = 6,                /* these four exchange the decks, and a random number */
    PACKET_DECK_ANSWER,
    PACKET_RANDOM,
    PACKET_RANDOM_ANSWER,
    PACKET_TRADE_END,
    PACKET_TRUNK,                   /* chooses cards for the trade */
    PACKET_TRADE_CARDS,
    PACKET_TRADE_CHOICE = 14,       /* the card that the player wants */
    PACKET_TRADE_AGREE,
    PACKET_TRADE_DONE,
    PACKET_RECIPE,
    PACKET_NO_RECIPE,
    PACKET_REFUSE,
    PACKET_ASK_TITLES,              /* sent by "Nightmare Troubadour", it seems */
    PACKET_TITLES,
    PACKET_ASK_CARDS,
    PACKET_CARDS                    /* one bit for each card: does the player have it */
};
/* Channels of the link. */
enum { CHANNEL_LIST = 2, CHANNEL_MENU, CHANNEL_TRADE = 6 };
#define DECK_PACKET_SIZE 0x126

/* The player's record as it is sent. */
typedef struct {
    u16 command;
    char friend[sizeof(Friend)];
} PlayerPacket;

/* ---- Main ---- */

/* The connection with a console nearby. */
enum {
    WIRELESS_OFF, WIRELESS_IDLE, WIRELESS_LOOKING = 3, WIRELESS_WAITING, WIRELESS_JOINED
};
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

/* Either kind of connection. */
/* Link_SetKind  LINK_KIND_... */
enum { LINK_KIND_NONE, LINK_KIND_WIRELESS, LINK_KIND_WIFI };
/* Link_Send  sends */
/* Link_Receive  receives */

/* What the duel has to know about both players: the first index is the player's place there. */
#include "duel_players.h"
#include "deck_cards.h"
struct NamedDeck;

typedef struct DwcUserData WifiUserRecord;
#include "duel_rewards.h"

/* Cards */
extern char *Card_GetName(int id);           /* its name */
/* Card_GetDeckLimit  how many a deck may have */
/* Both console and friend selection use the full return register. */
/* A byte result changes the comparison in both choice handlers. */
#define MAX_COPIES 3

/* The page with the text of a card, on two layers. */
struct CardTextState;
/* CardText_GetState  is it shown? then the card */
/* CardText_Init  sets it up */
/* CardText_IsEnabled  there is a card */
/* CardText_IsVisible  is it shown? */
/* CardText_SetVisible  shows or hides it */
/* CardText_SetCard  the text of this card */
/* CardText_HasMore  is there more text? */
/* CardText_TurnPage  turns the page */
/* CardText_Update  updates */
/* CardText_Draw  draws */

/* More of the sprites, and other things. */
/* Touch_GetStartPoint  where the stylus was put down */
extern Sprite *SpriteList_GetAffine(int engine, int index);  /* the matrix of turned sprites */
/* File_Exists  is there such a file? */
/* Text_LoadFontsTo  loads them to that place */
#define FONT_MEMORY_SIZE 0x80000
struct GraphicsFile;
/* Overlay_Request  load the overlays before switching to the next scene */
/* Scene_ReturnToPrevious  back to the scene before */
/* Duel_RunScene  the duel */
extern void MI_CpuCopy8(const void *src, void *dst, int size);

/* Pixels per step of the scroll bar. */
#define SCROLL_STEP 8

/* ---- This overlay ---- */

/* A cursor is four corners: the same sprite with other flips. */
typedef struct { u32 attr01[4]; } CursorFlips;

typedef struct {
    SpriteFiles endings;
    u32 unk10;
} SpriteEndingTable;

typedef struct {
    CursorFlips flips;
    u32 unk10;
} SearchCursorTable;

typedef struct {
    CursorFlips flips;
    u32 unk10, unk14;
} ConsolesCursorTable;

typedef struct {
    unsigned long long powers[12];
    u32 unk60;
} FriendCodeTable;
#define CURSOR_TILE 0x18

/* Pictures of the lists. A row has a sprite with 64 by 64 pixels for the head. */
#define PORTRAIT_PICTURES 0x3080
#define PORTRAIT_SIZE 0x1000
#define ATTR01_PORTRAIT (ATTR01_64X64 | ATTR01_256_COLOURS)
#define REQUEST_MAP 0x200                       /* the place of its window in the map of BG2 */
#define REQUEST_MAP_SIZE 0x280

/* The number of the picture of a player's head, from LOOKS_...: hair and face. */
#define PORTRAIT(looks) \
    ((((looks) & LOOKS_FACE) >> LOOKS_FACE_SHIFT) - 1) * 10 + ((looks) & LOOKS_HAIR)

/* GraphicsLoadRequest.layer; as a bit field it changes the order of instructions much further on. */
#define LAYER_WORD(load) ((u16 *)&(load))[10]

/* Shows or hides layers. */
static inline void SetPlanes(volatile u32 *dispcnt, u32 mask, int isOn) {
    u32 planes = (*dispcnt & PLANES_MASK) >> 8;

    if (isOn) {
        *dispcnt = (*dispcnt & ~PLANES_MASK) | PLANES(planes | mask);
    } else {
        *dispcnt = (*dispcnt & ~PLANES_MASK) | PLANES(planes & ~mask);
    }
}

/* The trade. */
extern void Ov022_LoadTradeCard(int slot, int card);

#endif /* GAME_OV022_CORE_H_ */
