/* 1.2/base and sp2: `smulbb`. 1.2/sp2p3 knows that a byte is never negative: `mul`. */
int f(unsigned char *p) { short a = *p; return a * 20; }
