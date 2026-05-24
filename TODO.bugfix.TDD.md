# TODO: CellWriter History Crash - Test-Driven Development Plan

## Problem Statement
CellWriter crashes with signal 11 when opening the history menu after exceeding HISTORY_MAX entries. The root cause is that the history array contains stale/garbage pointers beyond the valid entries, causing `g_ucs4_to_utf8()` to be called with invalid data.

**Current Symptoms:**
- First 3 entries (slots 0-2) are valid
- Slots 3-7 contain garbage pointers (e.g., `0xf0f0efef00eff0f1`)
- Menu loop iterates through garbage slots before crashing
- The fix to NULL-terminate isn't preventing this

## Root Cause (Hypothesis)
The history array has more data than expected:
1. Initial state: slots are partially initialized or contain old pointers
2. After history overflow, some slots are never explicitly set to NULL
3. The condition `history[i]` in the loop only checks for non-NULL, not validity
4. **KEY ISSUE:** We may need to clear the ENTIRE array, not just unused slots

## TDD Approach: Test-First, Then Fix

### Phase 1: Unit Tests (No GUI)
Create `test/test_history.c` to test history operations in isolation.

**Test 1.1: Initialize history array**
```c
TEST: history_initialized_to_null()
  - Call cell_widget_create_history()
  - Verify ALL HISTORY_MAX slots are NULL
  - Expected: true
```

**Test 1.2: Insert single entry**
```c
TEST: history_insert_single_entry()
  - Initialize history
  - Insert entry "a"
  - Verify history[0] = "a"
  - Verify history[1] = NULL
  - Verify history[2] = NULL (for HISTORY_MAX=3)
  - Expected: true
```

**Test 1.3: Insert and shift**
```c
TEST: history_insert_shift_entries()
  - Initialize history
  - Insert "a", "b", "c"
  - Verify: history = ["c", "b", "a", NULL, NULL, ...]
  - Insert "d"
  - Verify: history = ["d", "c", "b", NULL, NULL, ...]
  - Verify history[3] through history[HISTORY_MAX-1] are NULL
  - Expected: true
```

**Test 1.4: Overflow handling (HISTORY_MAX=3, insert 5 entries)**
```c
TEST: history_overflow_clears_unused_slots()
  - Initialize history
  - Insert 5 unique entries sequentially
  - After each insert, verify:
    - Valid entries in slots 0 to min(slot_count-1, HISTORY_MAX-1)
    - All slots >= valid_count are NULL
  - Expected: All assertions pass
```

**Test 1.5: Array bounds validation**
```c
TEST: history_all_slots_properly_initialized()
  - Initialize history
  - For each slot 0 to HISTORY_MAX-1:
    - Verify it's either NULL or a valid pointer
    - Never contains garbage (0xf0f0efef00eff0f1)
  - Expected: true
```

### Phase 2: Integration Tests
Create `test/test_history_menu.c` to test menu building without GTK display.

**Test 2.1: Menu loop bounds**
```c
TEST: menu_loop_respects_history_bounds()
  - Initialize history with 3 entries + 5 garbage slots
  - Simulate menu building loop logic
  - Count iterations
  - Verify loop stops after 3 iterations (only valid entries)
  - Expected: loop_count == 3
```

**Test 2.2: Pointer safety check**
```c
TEST: menu_validates_history_pointers()
  - Add defensive check: if (!history[i]) break;
  - Initialize history[0..2] = valid, history[3..7] = garbage
  - Call menu loop with defensive check
  - Verify: loop processes only slots 0-2
  - Expected: No crash, loop exits at slot 3
```

### Phase 3: System Tests (With GUI)
Script-based tests that automate user interactions.

**Test 3.1: Overflow + menu open (HISTORY_MAX=3, insert 4+)**
```bash
test_overflow_and_menu_open():
  - Start cellwriter with logging
  - Type character and press Enter (entry 1)
  - Type character and press Enter (entry 2)
  - Type character and press Enter (entry 3)
  - Type character and press Enter (entry 4 - overflow)
  - Click history button
  - Verify: Menu opens without crash
  - Verify: Menu shows exactly 3 items
  - Assert: No "Character out of range" errors
  - Assert: No signal 11
```

**Test 3.2: Menu selection after overflow**
```bash
test_menu_selection_after_overflow():
  - Follow test 3.1 through menu open
  - Select first item in menu (most recent entry)
  - Verify: Entry is restored to drawing area
  - Verify: No crash
```

**Test 3.3: Multiple overflows + repeated menu opens**
```bash
test_repeated_overflows_and_menu():
  - Insert 10 entries (with HISTORY_MAX=3)
  - Open/close menu 5 times
  - Verify: No crash at any point
  - Verify: Menu always shows 3 items (most recent)
```

## Implementation Checklist

### Immediate Actions
- [ ] Extract history operations into a separate module (`src/history.c`, `src/history.h`)
- [ ] Create unit test framework using simple C assertions (no external libs)
- [ ] Write Test 1.1 (initialize)
- [ ] Write Test 1.2 (single insert)
- [ ] Run tests and fix code until passing

### Per-Test Cycle
For each failing test:
1. Run test and observe failure
2. Add minimal code fix to make test pass
3. Verify no regression in previous tests
4. Commit test + fix
5. Move to next test

### Final Verification
- [ ] All 5 unit tests pass
- [ ] All 2 integration tests pass
- [ ] All 3 system tests pass
- [ ] Revert HISTORY_MAX to 16
- [ ] Run system tests with HISTORY_MAX=16, insert 20+ entries
- [ ] No crashes or memory errors

## File Structure
```
test/
  test_history.c          # Unit tests for history array operations
  test_history_menu.c     # Integration tests for menu loop
  test_runner.sh          # Automated system test script

src/
  history.c               # Extracted history functions (NEW)
  history.h               # History API (NEW)
  cellwidget.c            # Refactored to use history.c
```

## Expected Outcome
After TDD approach:
1. History operations are isolated and testable
2. Menu loop is safe with proper bounds checking
3. Array is always properly NULL-terminated
4. No garbage pointers are ever dereferenced
5. Crash is impossible, even with overflow scenarios
6. Future developers have test coverage to prevent regressions

## Success Criteria
- ✅ All tests pass
- ✅ No signal 11 crashes with any history size
- ✅ History menu shows only valid entries
- ✅ Menu selection works correctly
- ✅ Code is maintainable and testable
