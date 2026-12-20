#ifndef APP_FOLLOWUP_QUEUE_H
#define APP_FOLLOWUP_QUEUE_H
#include "app/tx/transaction_types.h"

/* Single owner: Monitor's event loop. No SDK calls from an ISR or a thread. */
bool followup_enabled(void);
bool followup_set_enabled(bool enabled);
bool followup_allowed(void);
bool followup_store(const transaction_t *source, bool confirmation);
int followup_count(bool confirmation);
void followup_poll(bool link_ready);
#endif
