typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021dad1c(int reversed) {
    Ov020_QueueCommand(0x57, (u16)reversed, 0, 0);
}
