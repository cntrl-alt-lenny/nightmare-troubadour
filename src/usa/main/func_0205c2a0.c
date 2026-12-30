#include "../game/base_ten.h"
typedef unsigned char u8;

/* Whether `left` is smaller than `right` in magnitude; the signs are not compared. */
int func_0205c2a0(const BaseTen *left, const BaseTen *right) {
    int i;
    int shared;
    int leftUsed;
    int rightUsed;

    if (left->digitBytes[0] == 0) {
        return right->digitBytes[0] != 0;
    }
    if (right->digitBytes[0] == 0) {
        return 0;
    }
    if (left->power10 == right->power10) {
        leftUsed = left->used;
        rightUsed = right->used;
        i = 0;
        shared = leftUsed;
        if (leftUsed > rightUsed) {
            shared = rightUsed;
        }
        for (; i < shared; i++) {
            u8 rightDigit = right->digitBytes[i];
            u8 leftDigit = left->digitBytes[i];

            if (leftDigit < rightDigit) {
                return 1;
            }
            if (rightDigit < leftDigit) {
                return 0;
            }
        }
        if (shared == leftUsed && i < rightUsed) {
            do {
                if (right->digitBytes[i] != 0) {
                    return 1;
                }
                i++;
            } while (i < right->used);
        }
        return 0;
    }
    return left->power10 < right->power10;
}
