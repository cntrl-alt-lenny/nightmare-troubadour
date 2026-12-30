#include "../game/sound_commands.h"

/* The table holds an address, an offset from the start of the archive, or 0. */
void *SND_GetWaveDataAddress(SndWaveArc *waveArc, int index) {
    int address;
    Snd_LockMutex();
    address = waveArc->waveOffset[index];
    if (address != 0) {
        if ((unsigned int)address < 0x2000000) {
            address = (int)((char *)waveArc + address);
        }
    } else {
        address = 0;
    }
    Snd_UnlockMutex();
    return (void *)address;
}
