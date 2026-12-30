#include "../game/ov000_shared.h"

#define REG_VCOUNT (*(volatile unsigned short *)0x04000006)

extern int func_ov000_021b8690(Ov000_0225a844 *node);
extern void Wireless_Update(void);
extern void func_02009050(void);
extern void OS_SleepThread(u16 *queue);

static inline int getVCount(void)
{
    return REG_VCOUNT;
}

void func_ov000_021b85b4(void)
{
    Ov000_0225a844 **head = &data_ov000_022718a4;
    Ov000_0225a844 *node;

    if (*head == 0)
        return;
    node = *head;
    while (node != 0) {
        if (getVCount() >= 0xbf && getVCount() < 0xc6) {
            if (node->unk0(node->unk4) != 0) {
                Ov000_0225a844 *next = node->unkC;
                func_ov000_021b8690(node);
                node = next;
            } else {
                node = node->unkC;
            }
        } else {
            Wireless_Update();
            func_02009050();
            OS_SleepThread(0);
        }
    }
}
