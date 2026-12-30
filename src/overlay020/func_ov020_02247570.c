typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int Ov020_CountActiveCards(int id);

int func_ov020_02247570(int player) {
    int cost = Ov020_CountActiveCards(0x132c) * 500;

    return data_ov020_0228104c[player & 1].lifePoints > cost;
}
