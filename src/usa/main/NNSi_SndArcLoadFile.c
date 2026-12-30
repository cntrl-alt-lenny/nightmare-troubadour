#include "../game/sequence_player.h"
#include "../game/sound_files.h"
#include <nitro/os_cache.h>

/* Reserve 32 extra bytes. Return zero for zero size, no heap, allocation failure or a short read. */
void *NNSi_SndArcLoadFile(int file, SndHeapDisposeCallback dispose, void *owner, int index,
    SndHeap *heap) {
    unsigned int size;
    void *memory;

    size = NNS_SndArcGetFileSize(file);
    if (size == 0) {
        return 0;
    }
    if (heap == 0) {
        return 0;
    }
    memory = NNS_SndHeapAlloc(heap, size + 32, dispose, owner, index);
    if (memory == 0) {
        return 0;
    }
    if (size != NNS_SndArcReadFile(file, memory, size, 0)) {
        return 0;
    }
    DC_StoreRange(memory, size);
    return memory;
}
