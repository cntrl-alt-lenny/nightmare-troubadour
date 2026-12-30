#ifndef GAME_THREAD_OPS_H_
#define GAME_THREAD_OPS_H_

#include <nitro/os_thread.h>
#include <nitro/os_message.h>

extern int OS_JamMessage(OSMessageQueue *c, void *value, int flagarg);
extern void OSi_InsertThreadToList(OSThread *thread);
extern void OSi_RemoveThreadFromList(OSThread *thread);

#endif /* GAME_THREAD_OPS_H_ */
