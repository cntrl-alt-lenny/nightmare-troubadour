#ifndef GAME_WIRELESS_PARENT_H_
#define GAME_WIRELESS_PARENT_H_

typedef struct {
    char unk00[0x20];
} ListRow;                          /* 0x20 bytes */

typedef struct ParentInfo {
    int unk00;
    unsigned char scanKey[12];                 /* compared by Wireless_AddParent */
    char unk10[0x2c];
    unsigned short gameInfoLength;   /* 0x3c */
    char unk3e[6];
    int gameId;                      /* 0x44 */
    char unk48[0x8];
    unsigned char data[sizeof(ListRow)];
    char unk70[0x50];
} ParentInfo;                        /* 0xc0 bytes */

#endif
