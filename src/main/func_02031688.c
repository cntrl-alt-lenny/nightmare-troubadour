typedef struct {
    int isReady;
} SoundStreamPlayer;

int func_02031688(SoundStreamPlayer *player) {
    return player->isReady != 0;
}
