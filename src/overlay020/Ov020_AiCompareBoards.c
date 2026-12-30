extern void func_ov020_022452a8(int player, int *attack, int *defence, int faceUpOnly);

int Ov020_AiCompareBoards(int player) {
    int theirAttack, theirDefence, ourAttack, ourDefence;
    int strongest;

    func_ov020_022452a8(1 - player, &theirAttack, &theirDefence, 1);
    func_ov020_022452a8(player, &ourAttack, &ourDefence, 0);
    strongest = theirAttack > theirDefence ? theirAttack : theirDefence;
    if (ourAttack > strongest) {
        return 2;
    }
    strongest = ourAttack > ourDefence ? ourAttack : ourDefence;
    if (theirAttack > strongest) {
        return -2;
    }
    return 0;
}
