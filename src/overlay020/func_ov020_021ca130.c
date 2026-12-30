typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} Ov020Player;

extern Ov020Player data_ov020_0228104c[];
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int Ov020_CountActiveCards(int id);

int func_ov020_021ca130(int player, int cardId) {
    if (Ov020_IsCardProhibited(cardId, -1) != 0) {
        return 0;
    }
    return data_ov020_0228104c[player & 1].lifePoints > Ov020_CountActiveCards(0x132c) * 500;
}
