#include "../game/sound.h"
#include "../game/sound_entry.h"

extern void func_02040968(SoundStreamPlayer *player, int fadeFrames);

void func_02040f7c(StreamHandle *handle, int fadeFrames) {
    SoundStreamPlayer *player = handle->player;

    if (player == 0) return;
    func_02040968(player, fadeFrames);
}
