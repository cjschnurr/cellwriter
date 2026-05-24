/* history.h - history buffer API */
#ifndef HISTORY_H
#define HISTORY_H

/* Do not include heavy GUI headers here; HISTORY_MAX should be defined by
 * including files (common.h). If missing, provide a default for unit tests. */
#ifndef HISTORY_MAX
#define HISTORY_MAX 16
#endif

void history_init(void);
void history_cleanup(void);
void history_insert(gunichar *entry); /* takes ownership of entry */
gunichar *history_get(int idx);
int history_count(void);

#endif /* HISTORY_H */
