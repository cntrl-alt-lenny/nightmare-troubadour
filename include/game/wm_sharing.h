#ifndef GAME_WM_SHARING_H
#define GAME_WM_SHARING_H

/* Data sharing: every console gives a few bytes, the parent joins them to a set and sends it to
 * all. Four sets take turns. */
#define WM_SHARED_SET_COUNT 4

typedef struct WmSharedSet {
    char unk00[0x200];
} WmSharedSet;                  /* 0x200 bytes */

typedef struct WmDataSharing {
    char unk00[0x810];
    unsigned short stride;      /* 0x810: bytes from each console */
    char unk812[0xe];
} WmDataSharing;                /* 0x820 bytes, cleared in WM_StartDataSharing */

#endif
