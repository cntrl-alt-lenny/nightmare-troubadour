#ifndef GAME_OV020_DIALOG_TEXT_H_
#define GAME_OV020_DIALOG_TEXT_H_

#include "game/dialog_text.h"
/* Values below 0x20000 are dialogue numbers. Larger values point to text. */
#define DIALOG_ADDRESS_MASK 0xfffe0000

void Ov020_AppendDialogText(char *destination, unsigned int text);
void Ov020_AppendDialogNumber(char *destination, int value);

void Ov020_CopyDialogText(char *destination, unsigned int text);
void Ov020_FormatDialogNumber(char *destination, const char *format, int value);
void Ov020_FormatText(char *destination, int format, const char *replacement);

#endif /* GAME_OV020_DIALOG_TEXT_H_ */
