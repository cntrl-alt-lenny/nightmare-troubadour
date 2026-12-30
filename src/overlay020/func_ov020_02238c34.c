typedef unsigned char u8;
typedef unsigned short u16;

extern void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov020_02238c34(int player, int slot, int count, int prediction) {
    Ov020_StartPlayerRequest(player, 17, slot, (u8)count | ((u8)prediction << 8));
}
