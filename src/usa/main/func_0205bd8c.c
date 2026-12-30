typedef struct BaseTen {
    signed char negative;
    unsigned char unk01;
    short power10;
    unsigned char used;
    unsigned char digitBytes[32];
} BaseTen;

extern int func_0205e210(double a, double b);
extern double func_0205d7a0(double a, double b);
extern double func_0205b1c0(double x, int *exponent);
extern int func_0205ccf8(unsigned int value);
extern void __two_exp(BaseTen *out, int exponent);
extern double func_0205b280(double x, int n);
extern unsigned long long func_0205d190(double value);
extern void func_0205cb04(BaseTen *out, unsigned long long value);
extern void __timesdec(BaseTen *product, const BaseTen *left, const BaseTen *right);

static inline int classify(double x) {
    switch (((int *)&x)[1] & 0x7ff00000) {
    case 0x7ff00000:
        if ((((int *)&x)[1] & 0xfffff) || ((int *)&x)[0]) {
            return 1;
        }
        return 2;
    case 0:
        if ((((int *)&x)[1] & 0xfffff) || ((int *)&x)[0]) {
            return 5;
        }
        return 3;
    }
    return 4;
}

static inline int countTrailingZeros(double x) {
    unsigned int *words = (unsigned int *)&x;

    if (words[0] != 0) {
        return func_0205ccf8(words[0]);
    }
    return func_0205ccf8(words[1] | 0x100000) + 32;
}

void func_0205bd8c(BaseTen *out, double value) {
    unsigned char sign = (((int *)&value)[1] & 0x80000000) != 0;
    double original = value;
    double fraction;
    int exponent;
    int significantBits;
    BaseTen digits;
    BaseTen power;

    if (func_0205e210(0.0, original)) {
        out->negative = sign;
        out->power10 = 0;
        out->used = 1;
        out->digitBytes[0] = 0;
        return;
    }
    if (classify(original) <= 2) {
        out->negative = sign;
        out->power10 = 0;
        out->used = 1;
        out->digitBytes[0] = classify(value) == 1 ? 'N' : 'I';
        return;
    }
    if (sign) {
        value = func_0205d7a0(0.0, original);
    }
    fraction = func_0205b1c0(value, &exponent);
    significantBits = 53 - countTrailingZeros(fraction);
    __two_exp(&power, exponent - significantBits);
    func_0205cb04(&digits, func_0205d190(func_0205b280(fraction, significantBits)));
    __timesdec(out, &digits, &power);
    out->negative = sign;
}
