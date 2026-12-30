typedef struct ThreadQueue {
    unsigned short unk0;
    unsigned short unk2;
} ThreadQueue;

typedef struct MessageQueue {
    ThreadQueue unk0;
    void **unk4;
    int unk8;
    int unkc;
    int unk10;
} MessageQueue;

void func_02048ec4(MessageQueue *queue, void **messages, int capacity) {
    queue->unk0.unk0 = 0;
    queue->unk0.unk2 = 0;
    queue->unk4 = messages;
    queue->unk8 = capacity;
    queue->unkc = 0;
    queue->unk10 = 0;
}
