#include <nnsys/gfd.h>
typedef unsigned int u32;

extern VramNode *data_021ad904;

extern VramNode *func_02034ad8(VramNode *nodes, u32 count);
extern int func_02034a64(VramNode **list, VramNode **freeList, u32 a, u32 b);

void func_02034ee4(void) {
    data_021ad900.spare = func_02034ad8(data_021ad900.work, data_021ad900.workBytes / sizeof(VramNode));
    func_02034b28(&data_021ad900.head);
    func_02034a64(&data_021ad900.head, &data_021ad904, 0, data_021ad900.bytes);
}
