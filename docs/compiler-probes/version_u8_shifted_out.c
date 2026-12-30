/* The high byte of a byte: 1.2/base and sp2 compute it, 1.2/sp2p3 passes 0. */
extern int g(int, int);
int f(int k) { unsigned char a = k; return g(a, ((unsigned short)a >> 8) & 0xff); }
