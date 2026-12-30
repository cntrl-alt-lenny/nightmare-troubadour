/* From our own matched code. The most significant digit comes first. 'I' or 'N' as the first digit
 * is infinity or NaN. */
#ifndef GAME_BASE_TEN_H_
#define GAME_BASE_TEN_H_

#define BASE_TEN_DIGITS 32

typedef struct BaseTen {
    signed char negative;                      /* 0x00 */
    unsigned char unk01;
    short power10;                             /* 0x02 */
    unsigned char used;                        /* 0x04: digits in use */
    unsigned char digitBytes[BASE_TEN_DIGITS]; /* 0x05 */
} BaseTen;                                     /* 0x26 */

/* What __num2dec is asked for. */
typedef struct DigitRequest {
    unsigned char unk00;
    short requestedDigits; /* 0x02 */
} DigitRequest;

extern void __dorounddecup(BaseTen *number, int count);
extern int __equals_dec(const BaseTen *left, const BaseTen *right);
extern void __num2dec(const DigitRequest *request, double value, BaseTen *out);
extern void func_0205ca78(BaseTen *out, double value);
extern void __rounddec(BaseTen *number, int count);
extern void __str2dec(BaseTen *out, const char *text, int power10);
extern void __timesdec(BaseTen *product, const BaseTen *left, const BaseTen *right);
extern void __two_exp(BaseTen *out, int exponent);

#endif
