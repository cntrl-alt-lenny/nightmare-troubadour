typedef struct StreamPlayer {
    unsigned char pad0[0xc4];
} StreamPlayer;

extern StreamPlayer data_021ad2a4[];

StreamPlayer *func_0203169c(int idx) {
    return &data_021ad2a4[idx];
}
