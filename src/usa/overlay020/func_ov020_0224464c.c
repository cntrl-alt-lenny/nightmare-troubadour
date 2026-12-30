extern int Ov020_GetCopyCardId(int copy);
extern int func_ov020_021c3fbc(int player, int card);

int func_ov020_0224464c(int player, int copy) {
    int id = Ov020_GetCopyCardId(copy);
    int level = func_ov020_021c3fbc(player, copy);

    switch (id) {
    case 0x1386:
    case 0x1387:
    case 0x1388:
    case 0x16ec:
        return 3;
    }
    if (level <= 4) {
        return 0;
    }
    if (level <= 6) {
        return 1;
    }
    return 2;
}
