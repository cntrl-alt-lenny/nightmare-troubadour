typedef unsigned short u16;

extern u16 data_021ac294;
extern u16 data_021ac29c;
extern int func_02031958(void);

int func_0202d460(void) {
    int flags = 0;

    if ((data_021ac29c | data_021ac294) > 0) {
        flags = 1;
    }
    if (func_02031958() != 0) {
        flags |= 2;
    }
    return flags;
}
