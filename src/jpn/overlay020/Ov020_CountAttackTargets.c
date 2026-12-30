#include "../game/ov020_attack.h"

int Ov020_CountAttackTargets(int a, int b) {
    int i;
    int count = 0;
    for (i = 0; i <= 4; i++) {
        if (Ov020_CanAttackMonster(a, b, 1 - a, i, 1) != 0) {
            count++;
        }
    }
    return count;
}
