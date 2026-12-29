#include "game/scene.h"

extern MemoryState gMemoryState;

/* Asks for a change of overlays: two indices of the overlay table (second may be -1) and the
 * function that runs after it, or null. */
void Overlay_Request(int first, int second, SceneStep start) {
    gMemoryState.requested = first;
    gMemoryState.requestedSecond = second;
    gMemoryState.pending = 1;
    gMemoryState.start = start;
}
