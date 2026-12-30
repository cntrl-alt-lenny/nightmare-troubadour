/* main 0x02041cac, RemoveCommandByPlayer: the same with three locals. */
typedef struct { int link[2]; void *player; } Command;
extern int func_02049ef4(void);
extern void func_02049f08(int irq);
extern Command *func_020331e4(void *list, Command *node);
extern void func_020331fc(void *list, Command *node);
extern void func_02041c74(Command *node);

void func_02041cac(void *list, void *player) {
#ifndef OTHER
    int irq;
    Command *node;
    Command *next;
#else
    Command *next;
    Command *node;
    int irq;
#endif

    irq = func_02049ef4();
    node = func_020331e4(list, 0);
    while (node != 0) {
        next = func_020331e4(list, node);
        if (node->player == player) {
            func_020331fc(list, node);
            func_02041c74(node);
        }
        node = next;
    }
    func_02049f08(irq);
}
