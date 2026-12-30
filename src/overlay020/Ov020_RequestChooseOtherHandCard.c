typedef unsigned short u16;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov020_RequestChooseOtherHandCard(int player, int effectId, int value) {
    Ov020_StartPlayerRequest(player, 5, (u16)effectId, (u16)value);
}
