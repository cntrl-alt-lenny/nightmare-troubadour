#ifndef GAME_OV020_SCREEN_COMMAND_H_
#define GAME_OV020_SCREEN_COMMAND_H_

/* The definition takes the last three words together as ScreenArgs. Passing that
 * record by value here adds stack copies, so callers pass the words separately. */
extern int Ov020_StartScreenCommand(int command, int first, int second, int third);

#endif
