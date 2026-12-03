# 2-Minute Demo Script (in front of your teacher)
1. Run the program. Say: "This is a priority queue using a sorted linked list."
2. Choose 6 (demo data), then 3 (display). Point out: Asha and Arjun (priority 1) are first, and Ravi is ahead of Meena (both priority 3) because he arrived first.
3. Choose 2 (treat next): Asha is removed from the front.
4. Choose 4, search ID 103: shows position.
5. Choose 1 and enter ID 101 again: shows "Duplicate ID". Enter priority 9: "Invalid priority".
6. Choose 5, remove ID 104. Choose 3 to show the result.
7. Choose 7 to exit.

# Likely Viva Questions and Short Answers
**Why a priority queue, not a normal queue?** A normal queue serves by arrival only, so a critical patient could wait behind minor cases.

**Why a linked list, not an array?** No shifting on insertion, no fixed size problem, and removing the front is O(1).

**Why is registering O(n)?** We walk the list to find the sorted position. A heap would make it O(log n) but is harder to explain and does not keep FIFO order for equal priorities by default.

**How do you keep FIFO for equal priorities?** In insertSorted, we move forward while the next node's priority is less than or EQUAL to the new one, so the new patient goes after existing patients of the same priority.

**What happens when the queue is empty or full?** Every operation checks first: count == 50 for full, head == NULL for empty.

**Why free() the node?** To avoid memory leaks after a patient is treated or removed; freeAll() clears the list on exit.

**Where would this be used in real life?** Hospital triage, CPU process scheduling, airline boarding by priority.

# Extra demo steps for the new features
- Option 3 (peek): shows who is next without removing them.
- Option 7 (change priority): change Kiran (ID 104) to priority 1, then option 4 to show Kiran jumped ahead.
- Option 8: show only priority 1 patients.
- Option 9: show the statistics (counts per level, average age).
- Option 10 then 11: save to queue.txt, remove someone, load the file back to restore the queue.

# Extra viva questions
**How does Change Priority work?** We unlink the node from the list, change its priority, and call insertSorted again so it lands in the right place.

**Why does a patient moved to an existing priority go behind the others at that level?** insertSorted places a node after all nodes with equal priority, to keep fairness (FIFO).

**What is the file format?** One patient per line: id|name|age|priority, saved in queue order. On load, each line is validated and bad lines are skipped.

**Why free() before loading a file?** Loading replaces the current queue, so we free the old nodes first to avoid a memory leak.
