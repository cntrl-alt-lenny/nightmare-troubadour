#include "game/sound.h"
#include "game/sound_entry.h"

extern void func_02031830(SoundStreamPlayer *player, int fadeFrames);

void func_02031804(StreamHandle *handle, int fadeFrames) {
    SoundStreamPlayer *player = handle->player;

    if (player == 0) return;
    func_02031830(player, fadeFrames);
}
