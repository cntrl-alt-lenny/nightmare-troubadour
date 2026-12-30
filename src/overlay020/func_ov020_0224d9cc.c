typedef unsigned char u8;

typedef struct {
    int lifePoints;
    u8 pad4[0x7cc - 4];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_02244db8(int player, int target);

int func_ov020_0224d9cc(int player) {
    int own = func_ov020_02244db8(player, player);
    int other = func_ov020_02244db8(player, 1 - player);

    return other - own >= data_ov020_0228104c[player & 1].lifePoints;
}
