typedef struct StreamPlayer StreamPlayer;

typedef struct StreamHandle {
    StreamPlayer *player;
} StreamHandle;

extern void func_02031830(StreamPlayer *player, int fadeFrames);

void func_02031804(StreamHandle *handle, int fadeFrames) {
    StreamPlayer *player = handle->player;

    if (player == 0) return;
    func_02031830(player, fadeFrames);
}
