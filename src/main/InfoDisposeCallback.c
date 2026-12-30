#include "game/sound_files.h"

/* The sound heap calls it when the memory with an archive's info block goes. */
void InfoDisposeCallback(void *memory, int size, int arc, int unused) {
    ((SndArc *)arc)->info = 0;
}
