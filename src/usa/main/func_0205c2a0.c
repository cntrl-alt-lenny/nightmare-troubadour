typedef unsigned char u8;

typedef struct {
    char sign;
    char pad1;
    short power10;
    u8 used;
    u8 digits[32];
} BaseTen;

/* Whether `left` is smaller than `right` in magnitude; the signs are not compared. */
int func_0205c2a0(const BaseTen *left, const BaseTen *right) {
    int i;
    int shared;
    int leftUsed;
    int rightUsed;

    if (left->digits[0] == 0) {
        return right->digits[0] != 0;
    }
    if (right->digits[0] == 0) {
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
            u8 rightDigit = right->digits[i];
            u8 leftDigit = left->digits[i];

            if (leftDigit < rightDigit) {
                return 1;
            }
            if (rightDigit < leftDigit) {
                return 0;
            }
        }
        if (shared == leftUsed && i < rightUsed) {
            do {
                if (right->digits[i] != 0) {
                    return 1;
                }
                i++;
            } while (i < right->used);
        }
        return 0;
    }
    return left->power10 < right->power10;
}
