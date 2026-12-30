typedef struct {
    char pad0[4];
    char unk4[0xaa];
    unsigned char unkae[2];
    char padb0[8];
    unsigned short unkb8;
} StreamPlayer;

extern signed char data_021acfc0[];
extern const unsigned char data_020633e4[];
extern int func_0204033c(void *stream, int count, const unsigned char *channels);

int func_020321c8(StreamPlayer *player) {
    unsigned int j;
    int i;
    signed char *used;
    const unsigned char *order;
    unsigned int channel;

    player->unkae[0] = player->unkae[1] = 0xff;
    used = data_021acfc0;
    for (i = player->unkb8 - 1; i >= 0; i--) {
        for (j = 0, order = data_020633e4; j < 16; j++, order++) {
            channel = *order;
            if (used[channel] == 0) {
                used[channel] = 1;
                player->unkae[i] = channel;
                break;
            }
        }
    }
    return func_0204033c(player->unk4, player->unkb8, player->unkae) != 0;
}
