#define REG_VCOUNT (*(volatile unsigned short *)0x04000006)

typedef struct Node {
    int (*unk0)(void *);
    void *unk4;
    struct Node *unk8;
    struct Node *unkC;
} Node;

extern Node *data_ov000_0225a844;
extern int func_ov000_021ba73c(Node *node);
extern void Wireless_Update(void);
extern void func_020091d8(void);
extern void OS_SleepThread(void *arg0);

static inline int getVCount(void)
{
    return REG_VCOUNT;
}

void func_ov000_021ba660(void)
{
    Node **head = &data_ov000_0225a844;
    Node *node;

    if (*head == 0)
        return;
    node = *head;
    while (node != 0) {
        if (getVCount() >= 0xbf && getVCount() < 0xc6) {
            if (node->unk0(node->unk4) != 0) {
                Node *next = node->unkC;
                func_ov000_021ba73c(node);
                node = next;
            } else {
                node = node->unkC;
            }
        } else {
            Wireless_Update();
            func_020091d8();
            OS_SleepThread(0);
        }
    }
}
