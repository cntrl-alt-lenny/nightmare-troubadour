#include "../game/sound_commands.h"
#include "../game/sound_files.h"

void SingleWaveDisposeCallback(void *memory, int size, void *waveArc, int index) {
    if (memory == SND_GetWaveDataAddress(waveArc, index)) {
        SND_SetWaveDataAddress(waveArc, index, 0);
    }
    SND_InvalidateWaveData((int)memory, (int)memory + size);
}
