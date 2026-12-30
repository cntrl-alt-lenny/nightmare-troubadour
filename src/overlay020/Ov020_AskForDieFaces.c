extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);

void Ov020_AskForDieFaces(int text, int count) {
    Ov020_StartScreenCommand(0x31, 9, text, count);
}
