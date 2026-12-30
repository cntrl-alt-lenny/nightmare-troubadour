#include "../game/sound.h"
#include "../game/sound_entry.h"

extern void func_02040928(SoundStreamPlayer *player, int fadeFrames);

void func_02040f3c(StreamHandle *handle, int fadeFrames) {
    SoundStreamPlayer *player = handle->player;

    if (player == 0) return;
    func_02040928(player, fadeFrames);
}
