#ifndef GAME_FILE_IO_H_
#define GAME_FILE_IO_H_

#include "game/memory.h"

/* Read files and unpack compressed data. */

extern void Compression_InitLzUnpacker(Unpacker *unpacker, void *dst, int *header);
extern int File_Exists(const char *path);

#endif /* GAME_FILE_IO_H_ */
