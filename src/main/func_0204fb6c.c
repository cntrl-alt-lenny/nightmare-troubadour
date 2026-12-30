typedef unsigned short u16;
typedef unsigned long long u64;

typedef struct {
    u64 divNumer;
    u64 divDenom;
    u64 sqrtParam;
    u16 divMode;
    u16 sqrtMode;
} CpContext;

#define REG_DIVCNT (*(volatile u16 *)0x04000280)
#define REG_DIV_NUMER (*(volatile u64 *)0x04000290)
#define REG_DIV_DENOM (*(volatile u64 *)0x04000298)
#define REG_SQRTCNT (*(volatile u16 *)0x040002b0)
#define REG_SQRT_PARAM (*(volatile u64 *)0x040002b8)

void func_0204fb6c(CpContext *context) {
    context->divNumer = REG_DIV_NUMER;
    context->divDenom = REG_DIV_DENOM;
    context->divMode = REG_DIVCNT & 3;
    context->sqrtParam = REG_SQRT_PARAM;
    context->sqrtMode = REG_SQRTCNT & 1;
}
