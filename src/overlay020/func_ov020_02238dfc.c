typedef unsigned short u16;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov020_02238dfc(int player, int effectId, int value) {
    Ov020_StartPlayerRequest(player, 9, (u16)effectId, (u16)value);
}
