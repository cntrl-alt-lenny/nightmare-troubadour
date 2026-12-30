#include "../game/file_system.h"
typedef struct DestructorNode {
    struct DestructorNode *next;
    void (*dtor)(void *obj);
    void *obj;
} DestructorNode;

extern DestructorNode *data_021b4264;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int state);

static inline unsigned int total_size(FsOverlayInfo *info) {
    return info->ramSize + info->bssSize;
}

void FS_EndOverlay(FsOverlayInfo *info) {
    for (;;) {
        DestructorNode *head = 0;
        DestructorNode *tail = 0;
        int ramSize = info->ramSize;
        char *start = (char *)info->ramStart;
        unsigned int totalSize = total_size(info);
        char *end = start + ramSize;
        char *bssEnd = end + (totalSize - ramSize);
        int irq = OS_DisableIrq();
        DestructorNode *prev = 0;
        DestructorNode *first = data_021b4264;
        DestructorNode *node = first;

        while (node != 0) {
            DestructorNode *next = node->next;
            char *dtor = (char *)node->dtor;
            char *obj = node->obj;

            if ((dtor >= start && dtor < end) || (obj >= end && obj < bssEnd)) {
                if (tail != 0) {
                    tail->next = node;
                } else {
                    head = node;
                }
                if (first == node) {
                    data_021b4264 = next;
                    first = next;
                }
                node->next = 0;
                tail = node;
                if (prev != 0) {
                    prev->next = next;
                }
            } else {
                prev = node;
            }
            node = next;
        }
        OS_RestoreIrq(irq);
        if (head == 0) {
            return;
        }
        do {
            DestructorNode *next = head->next;

            if (head->dtor != 0) {
                head->dtor(head->obj);
            }
            head = next;
        } while (head != 0);
    }
}
