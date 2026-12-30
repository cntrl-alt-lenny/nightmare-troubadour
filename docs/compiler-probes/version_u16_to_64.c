/* A u16 widened to 64 bits without a cast. 1.2/base and sp2 take it as signed (`smull`, `asr #31`), 1.2/sp2p3 as
 * unsigned (`umull` and `mla`). */
long long product(int a, unsigned short b) { return (long long)a * b; }
long long sum(long long a, unsigned short *p) { return a + *p; }
