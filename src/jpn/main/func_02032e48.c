#include <nnsys/gfd.h>

extern PaletteManager data_021ab398;
extern void func_02032a8c(VramNode **head);
typedef unsigned int u32;

extern VramNode *data_021ab39c;

extern VramNode *func_02032a3c(VramNode *nodes, u32 count);
extern int func_020329c8(VramNode **list, VramNode **freeList, u32 a, u32 b);

void func_02032e48(void) {
    data_021ab398.spare = func_02032a3c(data_021ab398.work, data_021ab398.workBytes / sizeof(VramNode));
    func_02032a8c(&data_021ab398.head);
    func_020329c8(&data_021ab398.head, &data_021ab39c, 0, data_021ab398.bytes);
}
