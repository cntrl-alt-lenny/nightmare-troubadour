/* Only 1.2/b56 loads each address where it is used; base and later load them first. */
extern int g1, g2, table[];
void f(int i) { table[i] = 0; table[i + 1] = 0; g1 = g2; g2 = 0; }
