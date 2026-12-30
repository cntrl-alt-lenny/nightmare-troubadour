#ifndef GAME_MESSAGE_QUEUES_H_
#define GAME_MESSAGE_QUEUES_H_

#include <nitro/os_message.h>

extern OSMessageQueue gSndCaptureMessageQueue;

extern OSMessageQueue data_021b5810;
void func_02048ec4(OSMessageQueue *queue, void **messages, int capacity);

#endif
