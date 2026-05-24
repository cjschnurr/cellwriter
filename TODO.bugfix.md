# TODO: Fix CellWriter History Buffer Crash (Signal 11)

## Problem Summary
CellWriter crashes with signal 11 (segmentation fault) when the history menu is opened after exceeding the HISTORY_MAX entries. The crash occurs because:

1. The `history[]` array is static but NOT initialized to all zeros on every startup
2. After entries are shifted with `memmove()`, the unused slots at the end contain stale pointers
3. The menu loop iterates: `for (i = 0; history[i] && i < HISTORY_MAX; i++)` 
4. When `history[i]` points to freed memory or garbage (e.g., `0xf0f0efef00eff0f1`), dereferencing it causes a crash
5. The condition `history[i]` only checks if pointer is non-NULL, not if it's valid

## Root Cause Analysis from Logs
- After inserting 4 entries with HISTORY_MAX=3, the array looks like: `[entry4, entry3, entry2, garbage, garbage, garbage, garbage, garbage]`
- When menu tries to process history[3] through history[7], it encounters invalid pointers
- The `g_ucs4_to_utf8()` function is called with garbage input and either fails or hangs

## Solution Approach (Three-Part Fix)

### Part 1: Initialize history array to NULL (CRITICAL)
**File:** `src/cellwidget.c`
**Location:** In `cell_widget_create()` function where history is cleared
**Current code:**
```c
memset(history, 0, sizeof (history));
```
**Status:** This should work but verify it's being called

### Part 2: Always clear entire array after memmove
**File:** `src/cellwidget.c`
**Location:** In `cell_widget_insert()` function after memmove
**Current approach:** Loop to clear unused slots
**Issue:** Not sufficient - we need to ensure slots are initialized properly

### Part 3: Add bounds checking in menu loop
**File:** `src/cellwidget.c`
**Location:** In `cell_widget_show_buffer()` 
**Fix:** Add explicit NULL termination after valid entries
**Implement:**
```c
/* Explicitly terminate history array after valid entries */
if (i < HISTORY_MAX) {
    history[i] = NULL;
}
```

### Part 4: Validate pointer before processing
**File:** `src/cellwidget.c`
**Location:** In `cell_widget_show_buffer()` loop
**Add check:**
```c
if (!history[i]) break;  /* Defensive check */
```

## Implementation Steps

- [ ] **Step 1:** Verify `cell_widget_create()` is being called and properly initializing history
- [ ] **Step 2:** Add explicit NULL termination in `cell_widget_insert()` after all valid entries
- [ ] **Step 3:** Add defensive NULL check in menu loop before dereferencing history[i]
- [ ] **Step 4:** Rebuild with HISTORY_MAX=3 and test with 4+ entries
- [ ] **Step 5:** Open history menu multiple times to verify no crash
- [ ] **Step 6:** Select items from history menu to verify functionality
- [ ] **Step 7:** Test with HISTORY_MAX=16 and 17+ entries
- [ ] **Step 8:** Remove debug logging (keep only [HISTORY] and [MENU] prefixes for now)
- [ ] **Step 9:** Final build and commit

## Code Locations to Review
- `src/cellwidget.c:89` - Static history array declaration
- `src/cellwidget.c:2095` - History cleared in cell_widget_create()
- `src/cellwidget.c:1842-1899` - cell_widget_insert() function with history update
- `src/cellwidget.c:1957-2008` - cell_widget_show_buffer() menu building loop

## Expected Behavior After Fix
1. Entering 4+ inputs with HISTORY_MAX=3 should work without crash
2. Opening history menu should show exactly 3 items (the 3 most recent)
3. Selecting any history item should restore it to the drawing area
4. No garbage pointers should be dereferenced
5. All memory should be properly allocated and freed

## Verification Checklist
- [ ] No signal 11 crashes when opening history with overflow
- [ ] History menu shows only valid entries (max 3, or 16 when reverted)
- [ ] No "Character out of range" warnings for valid entries
- [ ] Selected history items display correctly
- [ ] Memory leaks: run with valgrind if possible
- [ ] Build clean with no errors
