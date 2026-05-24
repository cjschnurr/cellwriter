# Plan: Fix history dropdown crash and increase history buffer to 16

## Goal
- Prevent CellWriter from terminating when the history dropdown is opened and the history contents change.
- Increase the saved history buffer from 8 entries to 16 entries.

## Root cause
- The history dropdown menu stores raw pointers to entries from the shared `history[]` array.
- When `cell_widget_insert()` adds a new entry, it frees and shifts the `history[]` array.
- The menu items still hold pointers to the old entries, so activating an item after a history update can dereference invalid memory.

## Changes required
1. Update the history size constant from 8 to 16.
   - File: `src/common.h`

2. Decouple menu item callback data from the mutable `history[]` array.
   - In `cell_widget_show_buffer()`, create a stable copy of each history entry for each menu item.
   - Pass that copied pointer as the activation callback data.
   - Ensure menu item cleanup frees the copied data.
   - Consider whether to keep a separate destroy callback or reuse the existing cleanup path.

3. Review how `cell_widget_insert()` updates `history[]`.
   - Confirm that `g_free(history[slot])` and `memmove(...)` are still correct.
   - Verify that the copied menu item data is no longer affected by these updates.

4. Rebuild and run the application.
   - Ensure the history dropdown opens with 16 entries.
   - Reproduce the previous crash scenario by opening the dropdown, inserting new input, and then activating a prior history item.

## Implementation notes
- The safest approach is to copy each history entry when creating the menu item and keep ownership with the menu item.
- The activation callback should use the copied pointer and treat it as immutable.
- After the menu is destroyed, the copied pointers must be freed exactly once.

## Verification
- Build the project with `make`.
- Launch CellWriter and confirm the history dropdown can be opened.
- Insert more than 8 distinct entries and verify the dropdown remains usable.
- Confirm no crash occurs when selecting an older history item after new entries are inserted.
