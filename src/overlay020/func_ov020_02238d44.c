typedef unsigned char u8;
typedef unsigned short u16;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov020_02238d44(int player, int low, int high) {
    Ov020_StartPlayerRequest(player, 11, (u8)low | ((u8)high << 8), 0);
}
