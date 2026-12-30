#include "../game/base_ten.h"
typedef unsigned int u32;
typedef unsigned long long u64;

extern float data_0209215c;
extern const char data_020923fc[];
extern const double data_020923bc[8];

extern double Runtime_CopyDoubleSign(double magnitude, double sign);
extern int func_0205c2a0(const BaseTen *left, const BaseTen *right);
extern double func_0205d21c(u32 value);
extern double func_0205d258(int value);
extern double func_0205d298(double a, double b);
extern double func_0205cd74(double a, double b);
extern int func_0205e210(double a, double b);
extern double func_0205b564(double x, double y);
extern double func_0205f68c(double a, double b);
extern double func_0205b280(double x, int n);
extern int __equals_dec(const BaseTen *left, const BaseTen *right);
extern void func_0205bfe4(BaseTen *difference, const BaseTen *larger, const BaseTen *smaller);
extern double func_0205d7a0(double a, double b);

typedef union {
    double value;
    int words[2];
} DoubleWords;

static inline int classify(double x) {
    DoubleWords bits;

    bits.value = x;
    switch (bits.words[1] & 0x7ff00000) {
    case 0x7ff00000:
        if ((bits.words[1] & 0xfffff) || bits.words[0]) {
            return 1;
        }
        return 2;
    case 0:
        if ((bits.words[1] & 0xfffff) || bits.words[0]) {
            return 5;
        }
        return 3;
    }
    return 4;
}

static inline void divideBy(double *x, double by) {
    *x = func_0205f68c(*x, by);
}

static inline void multiplyBy(double *x, double by) {
    *x = func_0205d298(*x, by);
}

double func_0205b570(const BaseTen *decimal) {
    if (decimal->used == 0) {
        return Runtime_CopyDoubleSign(0.0, decimal->negative == 0 ? 1.0 : -1.0);
    }
    switch (decimal->digitBytes[0]) {
    case '0':
        return Runtime_CopyDoubleSign(0.0, decimal->negative == 0 ? 1.0 : -1.0);
    case 'I':
        return Runtime_CopyDoubleSign(data_0209215c, decimal->negative == 0 ? 1.0 : -1.0);
    case 'N': {
        double result;
        u64 *bits = (u64 *)&result;

        *bits = 0x7ff0000000000000ULL;
        if (decimal->negative) {
            *bits |= 0x8000000000000000ULL;
        }
        *bits |= 0x0008000000000000ULL;
        return result;
    }
    }
    {
        BaseTen digits = *decimal;
        unsigned char *digit = digits.digitBytes;
        unsigned char *end = digit + digits.used;
        double guess;
        int exponent;

        for (; digit < end; digit++) {
            *digit -= '0';
        }
        /* From the power of the last digit to the power of the first. */
        digits.power10 += digits.used - 1;
        exponent = digits.power10;
        {
            BaseTen largest;

            __str2dec(&largest, data_020923fc, 308);
            if (func_0205c2a0(&largest, &digits)) {
                return Runtime_CopyDoubleSign(data_0209215c, decimal->negative == 0 ? 1.0 : -1.0);
            }
        }
        digit = digits.digitBytes;
        guess = func_0205d21c(*digit++);
        while (digit < end) {
            u32 group = 0;
            int i;
            double product, sum;
            int count = (int)(end - digit) % 8;

            if (count == 0) {
                count = 8;
            }
            for (i = 0; i < count; i++, digit++) {
                group = group * 10 + *digit;
            }
            product = func_0205d298(guess, data_020923bc[count - 1]);
            sum = func_0205cd74(product, func_0205d21c(group));
            /* The double has no room for more digits. */
            if (group != 0 && func_0205e210(product, sum)) {
                break;
            }
            guess = sum;
            exponent -= count;
        }
        if (exponent < 0) {
            divideBy(&guess, func_0205b564(5.0, func_0205d258(-exponent)));
        } else {
            multiplyBy(&guess, func_0205b564(5.0, func_0205d258(exponent)));
        }
        guess = func_0205b280(guess, exponent);
        if (classify(guess) == 2) {
            *(u64 *)&guess = 0x7fefffffffffffffULL;
        }
        {
            BaseTen low, high, lowDiff, highDiff;
            double next;
            u64 *bits = (u64 *)&next;
            int guessedLow = 0;

            func_0205bd8c(&low, guess);
            if (!__equals_dec(&low, &digits)) {
                if (func_0205c2a0(&low, &digits)) {
                    guessedLow = 1;
                }
                next = guess;
                while (1) {
                    if (guessedLow) {
                        ++*bits;
                        if (classify(next) == 2) {
                            break;
                        }
                    } else {
                        --*bits;
                    }
                    func_0205bd8c(&high, next);
                    if (guessedLow && !func_0205c2a0(&high, &digits)) {
                        /* low and high now bracket the decimal */
                    } else if (!guessedLow && !func_0205c2a0(&digits, &high)) {
                        double swap;

                        lowDiff = low;
                        low = high;
                        high = lowDiff;
                        swap = guess;
                        guess = next;
                        next = swap;
                    } else {
                        low = high;
                        guess = next;
                        continue;
                    }
                    func_0205bfe4(&lowDiff, &digits, &low);
                    func_0205bfe4(&highDiff, &high, &digits);
                    if (__equals_dec(&lowDiff, &highDiff)) {
                        if (*(u64 *)&guess & 1) {
                            guess = next;
                        }
                    } else if (!func_0205c2a0(&lowDiff, &highDiff)) {
                        guess = next;
                    }
                    break;
                }
            }
        }
        if (digits.negative) {
            guess = func_0205d7a0(0.0, guess);
        }
        return guess;
    }
}
