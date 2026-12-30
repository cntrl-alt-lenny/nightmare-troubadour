#ifndef GAME_OV020_SCREEN_COMMAND_H_
#define GAME_OV020_SCREEN_COMMAND_H_

/* Callers pass the command in r0 and three more words in r1 to r3. */
extern int Ov020_StartScreenCommand(int command, int first, int second, int third);

#endif
