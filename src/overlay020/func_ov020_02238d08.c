typedef unsigned short u16;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov020_02238d08(int player, int effectId, int value) {
    Ov020_StartPlayerRequest(player, 14, (u16)effectId, (u16)value);
}
