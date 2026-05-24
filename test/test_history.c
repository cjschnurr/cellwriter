#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include "../src/common.h"
#include "../src/history.h"

static void fail(const char *msg)
{
    fprintf(stderr, "FAIL: %s\n", msg);
    exit(1);
}

int main(void)
{
    int i;
    history_init();
    if (history_count() != 0) fail("history_count should be 0 after init");

    /* Insert HISTORY_MAX + 1 distinct single-character entries */
    for (i = 0; i < HISTORY_MAX + 1; i++) {
        gunichar *s = g_malloc(sizeof(gunichar) * 2);
        /* cycle printable ASCII starting at 'A' */
        s[0] = 'A' + (i % 26);
        s[1] = 0;
        history_insert(s);
    }

    if (history_count() != HISTORY_MAX) fail("after overflow, count must be HISTORY_MAX");

    /* Most recent entry should be the last inserted (i.e., HISTORY_MAX)
       which cycles to 'A' + (HISTORY_MAX % 26) */
    gunichar expected = 'A' + ( (HISTORY_MAX) % 26 );
    if (!history_get(0)) fail("history_get(0) is NULL after inserts");
    if (history_get(0)[0] != expected) fail("most recent not at slot 0 after overflow");

    history_cleanup();
    printf("All history unit tests passed\n");
    return 0;
}
