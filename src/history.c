/* history.c - manage the input history buffer */
#include "config.h"
#include "common.h"
#include "history.h"
#include <string.h>
#include <stdio.h>

static gunichar *history_buf[HISTORY_MAX];

void history_init(void)
{
    memset(history_buf, 0, sizeof(history_buf));
}

void history_cleanup(void)
{
    int i;
    for (i = 0; i < HISTORY_MAX; i++) {
        if (history_buf[i]) {
            g_free(history_buf[i]);
            history_buf[i] = NULL;
        }
    }
}

int history_count(void)
{
    int i;
    for (i = 0; i < HISTORY_MAX; i++)
        if (!history_buf[i])
            break;
    return i;
}

gunichar *history_get(int idx)
{
    if (idx < 0 || idx >= HISTORY_MAX)
        return NULL;
    return history_buf[idx];
}

void history_insert(gunichar *entry)
{
    int i, slot;

    if (!entry)
        return;

    /* Simplified insert: drop the oldest, shift everything and insert new at 0 */
    if (history_buf[HISTORY_MAX - 1]) {
        g_free(history_buf[HISTORY_MAX - 1]);
        history_buf[HISTORY_MAX - 1] = NULL;
    }
    for (i = HISTORY_MAX - 1; i > 0; i--)
        history_buf[i] = history_buf[i - 1];
    history_buf[0] = entry;

}
