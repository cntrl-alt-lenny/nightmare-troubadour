#include "../game/sound_files.h"

/* The sound heap calls it when the memory with an archive's symbol block goes. */
void SymbolDisposeCallback(void *memory, int size, void *arc, int unused) {
    ((SndArc *)arc)->symbols = 0;
}
