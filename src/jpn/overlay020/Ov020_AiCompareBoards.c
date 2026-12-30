extern void Ov020_AiGetHighestAttackAndDefense(int player, int *attack, int *defence, int faceUpOnly);

int Ov020_AiCompareBoards(int player) {
    int theirAttack, theirDefence, ourAttack, ourDefence;
    int strongest;

    Ov020_AiGetHighestAttackAndDefense(1 - player, &theirAttack, &theirDefence, 1);
    Ov020_AiGetHighestAttackAndDefense(player, &ourAttack, &ourDefence, 0);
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
