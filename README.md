# Hospital Emergency Triage System

**Course:** 1BAI303 Data Structures and Applications
**Data structure:** Priority Queue implemented as a sorted singly linked list
**Team:** Harshit Kumar Maurya (1DS25AI039), Aarav Yadav (1DS25AI001)

## Problem
In an emergency room the most serious patient must be treated first, not the one who arrived first.
The program keeps waiting patients sorted by priority (1 = Critical ... 5 = Minor). Patients with the
same priority are served first-come, first-served. Capacity is 50 patients.

## How to run
```
gcc triage.c -o triage
./triage          (Windows: triage.exe)
```
Tip: choose option 12 first to load sample patients.

## Menu and complexity
| # | Operation | Time | Extra space |
|---|---|---|---|
| 1 | Register patient (sorted insert) | O(n) | O(1) |
| 2 | Treat next patient (delete head) | O(1) | O(1) |
| 3 | Peek next patient | O(1) | O(1) |
| 4 | Display queue | O(n) | O(1) |
| 5 | Search patient by ID | O(n) | O(1) |
| 6 | Remove patient by ID | O(n) | O(1) |
| 7 | Change patient priority (unlink + re-insert) | O(n) | O(1) |
| 8 | Display by priority level | O(n) | O(1) |
| 9 | Statistics | O(n) | O(1) |
| 10 | Save queue to file | O(n) | O(1) |
| 11 | Load queue from file | O(n^2) worst case* | O(n) |
| 12 | Load demo data | O(1) (6 fixed patients) | O(1) |
| 13 | Exit (free memory) | O(n) | O(1) |

*Each loaded line checks for a duplicate ID (O(n)) and then inserts; because the file is already in sorted order, inserts are quick but the duplicate check makes the total O(n^2).

## Validation covered
Empty queue, full queue (max 50), duplicate ID, invalid ID / age / priority / name, patient not found,
letters typed instead of numbers, missing file, bad lines in a file.
