extern int gOv020_PlayerTypes[];

extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021b8a00(int player, int text) {
    if (gOv020_PlayerTypes[player] == 1) {
        return;
    }
    Ov020_StartScreenCommand(0x31, 0, text, 0);
}
