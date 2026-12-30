#ifndef GAME_FILE_IO_H_
#define GAME_FILE_IO_H_

#include "../game/memory.h"

extern void Compression_InitLzUnpacker(Unpacker *unpacker, void *dst, int *header);

#endif /* GAME_FILE_IO_H_ */
