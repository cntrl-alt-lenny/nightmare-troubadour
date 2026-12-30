typedef struct {
    int isReady;
} SoundStreamPlayer;

int func_ov020_02265690(SoundStreamPlayer *player) {
    return player->isReady != 0;
}
