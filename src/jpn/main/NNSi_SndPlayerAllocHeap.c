#include "../game/sound_players.h"
#include "../game/sequence_player.h"
#include <nnsys/fnd.h>

extern void func_0203ed24(SndHeap *heap);

SndHeap *NNSi_SndPlayerAllocHeap(int idx, SndSeqPlayer *o) {
    SndPlayerGroup *e = &gNNSi_SndPlayers[idx];
    SndPlayerHeap *n = NNS_FndGetNextListObject(&e->heapList, 0);

    if (n == 0) {
        return 0;
    }
    NNS_FndRemoveListObject(&e->heapList, n);
    n->player = o;
    o->heap = n;
    func_0203ed24(n->heap);
    return n->heap;
}
