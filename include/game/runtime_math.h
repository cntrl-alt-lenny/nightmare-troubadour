#ifndef GAME_RUNTIME_MATH_H_
#define GAME_RUNTIME_MATH_H_

/* Low word quotient, high word remainder. */
extern unsigned long long _u32_div_f(unsigned int dividend, unsigned int divisor);
extern long long FX_GetDivResultFx64c(void);
extern int FX_GetSqrtResult(void);
extern void FX_InvAsync(unsigned int x);
extern int Fx_Divide(int numerator, int denominator);
extern int Fx_GetReciprocal(unsigned int value);
extern double Runtime_AbsoluteDouble(double value);
extern int Runtime_AbsoluteInt(int x);
extern double Runtime_CopyDoubleSign(double magnitude, double sign);
extern double nan(const char *tag);

#endif /* GAME_RUNTIME_MATH_H_ */
