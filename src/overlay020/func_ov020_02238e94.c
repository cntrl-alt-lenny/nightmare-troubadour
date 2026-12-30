typedef unsigned short u16;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov020_02238e94(int player, int value) {
    Ov020_StartPlayerRequest(player, 4, 0, (u16)value);
}
