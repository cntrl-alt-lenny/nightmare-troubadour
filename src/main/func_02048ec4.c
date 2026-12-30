#include "game/message_queues.h"
void func_02048ec4(OSMessageQueue *queue, void **messages, int capacity) {
    queue->sendQueue.waiting = 0;
    queue->recvQueue.waiting = 0;
    queue->slots = messages;
    queue->capacity = capacity;
    queue->first = 0;
    queue->used = 0;
}
