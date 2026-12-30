typedef unsigned short u16;

extern int Ov020_GetCopyCardId(int copy);
extern int func_ov020_0224464c(int player, int copy);
extern int func_ov020_022447a4(int player, int id, int mode, int chosen, u16 *tributes);

int func_ov020_022445b8(int player, int copy, int mode) {
    u16 tributes[6];
    int id = Ov020_GetCopyCardId(copy);
    int count = func_ov020_0224464c(player, copy);
    int chosen;

    for (chosen = 0; chosen < count; chosen++) {
        int tribute = func_ov020_022447a4(player, id, mode, chosen, tributes);
        if (tribute == -1) {
            return 0;
        }
        tributes[chosen] = tribute;
    }
    return 1;
}
