typedef unsigned short u16;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov020_02238d8c(int player, int effectId) {
    Ov020_StartPlayerRequest(player, 15, (u16)effectId, 0);
}
