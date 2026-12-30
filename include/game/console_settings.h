#ifndef GAME_CONSOLE_SETTINGS_H_
#define GAME_CONSOLE_SETTINGS_H_

typedef struct {
    unsigned char unk00[2];
    unsigned char unk02_0 : 4;
    unsigned char : 4;
    unsigned char birthday[2];    /* 0x03: sent in this order, month and day not distinguished */
    unsigned char unk05;
    unsigned short nickname[10];  /* 0x06 */
    unsigned char nicknameLength; /* 0x1a */
    unsigned char unk1b;
    unsigned short text[26];      /* 0x1c */
    unsigned char textLength;     /* 0x50 */
    unsigned char unk51[7];
    unsigned short rawX1, rawY1;
    unsigned char screenX1, screenY1;
    unsigned short rawX2, rawY2;
    unsigned char screenX2, screenY2;
    unsigned short language : 3;  /* 0x64 */
    unsigned short : 13;
    char unk66[0x16];
} ConsoleSettings;

#endif /* GAME_CONSOLE_SETTINGS_H_ */
