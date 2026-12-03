/*
 * ====================================================================
 *  HOSPITAL EMERGENCY TRIAGE SYSTEM  (extended version)
 *  Course        : 1BAI303 - Data Structures and Applications
 *  Data structure: Priority Queue implemented as a SORTED SINGLY LINKED LIST
 *  Team          : Harshit Kumar Maurya (1DS25AI039), Aarav Yadav (1DS25AI001)
 * --------------------------------------------------------------------
 *  Rules:
 *   - Priority 1 (Critical) ... 5 (Minor). Smaller number = treated first.
 *   - Same priority  -> first come, first served (FIFO).
 *   - Maximum 50 patients can wait at a time.
 *
 *  Menu:
 *    1  Register patient          8  Display by priority level
 *    2  Treat next patient        9  Statistics
 *    3  Peek next patient        10  Save queue to file
 *    4  Display queue            11  Load queue from file
 *    5  Search patient           12  Load demo data
 *    6  Remove patient           13  Exit
 *    7  Change patient priority
 * ====================================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50                      /* queue capacity */
#define NAME_LEN 50

/* ---------- node definition ---------- */
typedef struct Node {
    int id;
    char name[NAME_LEN];
    int age;
    int priority;
    struct Node *next;
} Node;

Node *head = NULL;                  /* front of queue = most urgent patient */
int count = 0;                      /* number of patients waiting */

const char *levelName(int p) {
    switch (p) {
        case 1: return "Critical";
        case 2: return "Severe";
        case 3: return "Moderate";
        case 4: return "Mild";
        default: return "Minor";
    }
}

/* ====================== input helpers ====================== */
int readInt(const char *prompt, int *out) {
    char buf[100], extra;
    printf("%s", prompt);
    if (!fgets(buf, sizeof buf, stdin)) return 0;
    return sscanf(buf, "%d %c", out, &extra) == 1;      /* rejects letters */
}

int readString(const char *prompt, char *dest, int size) {
    printf("%s", prompt);
    if (!fgets(dest, size, stdin)) return 0;
    dest[strcspn(dest, "\n")] = '\0';
    return strlen(dest) > 0;
}

/* ====================== basic helpers ====================== */
Node *findNode(int id) {
    for (Node *t = head; t != NULL; t = t->next)
        if (t->id == id) return t;
    return NULL;
}

Node *makeNode(int id, const char *name, int age, int priority) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (n == NULL) return NULL;
    n->id = id;
    strncpy(n->name, name, NAME_LEN - 1);
    n->name[NAME_LEN - 1] = '\0';
    n->age = age;
    n->priority = priority;
    n->next = NULL;
    return n;
}

/* Insert in sorted position. Equal priority goes AFTER existing ones (FIFO). */
void insertSorted(Node *n) {
    if (head == NULL || n->priority < head->priority) {
        n->next = head;
        head = n;
    } else {
        Node *t = head;
        while (t->next != NULL && t->next->priority <= n->priority)
            t = t->next;
        n->next = t->next;
        t->next = n;
    }
    count++;
}

void freeAll(void) {
    while (head != NULL) {
        Node *t = head;
        head = head->next;
        free(t);
    }
    count = 0;
}

void printRow(int pos, Node *t) {
    printf("%-5d %-6d %-20s %-5d %d (%s)\n", pos, t->id, t->name, t->age, t->priority, levelName(t->priority));
}

void printHeader(void) {
    printf("\n%-5s %-6s %-20s %-5s %s\n", "Pos", "ID", "Name", "Age", "Priority");
    printf("-----------------------------------------------------------\n");
}

/* ====================== 1. Register ====================== */
void registerPatient(void) {
    int id, age, pr;
    char name[NAME_LEN];

    if (count == MAX) { printf("Queue FULL. Cannot register more patients.\n"); return; }
    if (!readInt("Enter patient ID: ", &id) || id <= 0) { printf("Invalid ID.\n"); return; }
    if (findNode(id) != NULL) { printf("Duplicate ID. Patient already registered.\n"); return; }
    if (!readString("Enter patient name: ", name, sizeof name)) { printf("Invalid name.\n"); return; }
    if (strchr(name, '|') != NULL) { printf("Invalid name (character | not allowed).\n"); return; }
    if (!readInt("Enter age (0-120): ", &age) || age < 0 || age > 120) { printf("Invalid age.\n"); return; }
    if (!readInt("Enter priority (1=Critical ... 5=Minor): ", &pr) || pr < 1 || pr > 5) { printf("Invalid priority.\n"); return; }

    Node *n = makeNode(id, name, age, pr);
    if (n == NULL) { printf("Memory allocation failed.\n"); return; }
    insertSorted(n);
    printf("Patient %s registered with priority %d (%s).\n", name, pr, levelName(pr));
}

/* ====================== 2. Treat next ====================== */
void treatNext(void) {
    if (head == NULL) { printf("Queue EMPTY. No patients waiting.\n"); return; }
    Node *t = head;
    head = head->next;
    printf("Now treating: ID %d, %s, age %d, priority %d (%s)\n", t->id, t->name, t->age, t->priority, levelName(t->priority));
    free(t);
    count--;
}

/* ====================== 3. Peek next ====================== */
void peekNext(void) {
    if (head == NULL) { printf("Queue EMPTY. No patients waiting.\n"); return; }
    printf("Next patient: ID %d, %s, age %d, priority %d (%s)\n", head->id, head->name, head->age, head->priority, levelName(head->priority));
}

/* ====================== 4. Display ====================== */
void display(void) {
    if (head == NULL) { printf("Queue EMPTY.\n"); return; }
    printHeader();
    int pos = 1;
    for (Node *t = head; t != NULL; t = t->next) printRow(pos++, t);
    printf("Total waiting: %d\n", count);
}

/* ====================== 5. Search ====================== */
void searchPatient(void) {
    int id, pos = 1;
    if (head == NULL) { printf("Queue EMPTY.\n"); return; }
    if (!readInt("Enter patient ID to search: ", &id)) { printf("Invalid ID.\n"); return; }
    for (Node *t = head; t != NULL; t = t->next, pos++) {
        if (t->id == id) {
            printf("Found: %s, age %d, priority %d (%s), position %d in queue.\n", t->name, t->age, t->priority, levelName(t->priority), pos);
            return;
        }
    }
    printf("Patient not found.\n");
}

/* ====================== 6. Remove by ID ====================== */
void removePatient(void) {
    int id;
    if (head == NULL) { printf("Queue EMPTY. Nothing to remove.\n"); return; }
    if (!readInt("Enter patient ID to remove: ", &id)) { printf("Invalid ID.\n"); return; }

    Node *t = head, *prev = NULL;
    while (t != NULL && t->id != id) { prev = t; t = t->next; }
    if (t == NULL) { printf("Patient not found.\n"); return; }

    if (prev == NULL) head = t->next; else prev->next = t->next;
    printf("Removed patient %s (ID %d).\n", t->name, t->id);
    free(t);
    count--;
}

/* ====================== 7. Change priority ====================== */
/* A patient's condition can get better or worse: unlink the node, change its
   priority, then insert it again at the correct sorted position. */
void changePriority(void) {
    int id, pr;
    if (head == NULL) { printf("Queue EMPTY. Nothing to update.\n"); return; }
    if (!readInt("Enter patient ID: ", &id)) { printf("Invalid ID.\n"); return; }

    Node *t = head, *prev = NULL;
    while (t != NULL && t->id != id) { prev = t; t = t->next; }
    if (t == NULL) { printf("Patient not found.\n"); return; }

    if (!readInt("Enter new priority (1-5): ", &pr) || pr < 1 || pr > 5) { printf("Invalid priority.\n"); return; }
    if (pr == t->priority) { printf("Priority unchanged.\n"); return; }

    if (prev == NULL) head = t->next; else prev->next = t->next;   /* unlink */
    count--;
    t->priority = pr;
    t->next = NULL;
    insertSorted(t);                                               /* re-insert */
    printf("%s moved to priority %d (%s).\n", t->name, pr, levelName(pr));
}

/* ====================== 8. Display by priority level ====================== */
void displayByLevel(void) {
    int pr, pos = 1, found = 0;
    if (head == NULL) { printf("Queue EMPTY.\n"); return; }
    if (!readInt("Enter priority level to show (1-5): ", &pr) || pr < 1 || pr > 5) { printf("Invalid priority.\n"); return; }
    printHeader();
    for (Node *t = head; t != NULL; t = t->next, pos++) {
        if (t->priority == pr) { printRow(pos, t); found++; }
    }
    if (!found) printf("No patients with priority %d.\n", pr);
    else printf("Patients at this level: %d\n", found);
}

/* ====================== 9. Statistics ====================== */
void statistics(void) {
    int perLevel[6] = {0}, total = 0;
    Node *oldest = NULL, *youngest = NULL;
    if (head == NULL) { printf("Queue EMPTY. No statistics.\n"); return; }

    for (Node *t = head; t != NULL; t = t->next) {
        perLevel[t->priority]++;
        total += t->age;
        if (oldest == NULL || t->age > oldest->age) oldest = t;
        if (youngest == NULL || t->age < youngest->age) youngest = t;
    }
    printf("\n----- Queue Statistics -----\n");
    printf("Patients waiting : %d of %d\n", count, MAX);
    for (int p = 1; p <= 5; p++)
        printf("Priority %d (%-8s): %d\n", p, levelName(p), perLevel[p]);
    printf("Average age      : %.1f\n", (double)total / count);
    printf("Oldest patient   : %s (%d)\n", oldest->name, oldest->age);
    printf("Youngest patient : %s (%d)\n", youngest->name, youngest->age);
    printf("Next to be treated: %s\n", head->name);
}

/* ====================== 10. Save to file ====================== */
void saveToFile(void) {
    char fname[100];
    if (head == NULL) { printf("Queue EMPTY. Nothing to save.\n"); return; }
    if (!readString("Enter file name to save (e.g. queue.txt): ", fname, sizeof fname)) { printf("Invalid file name.\n"); return; }
    FILE *fp = fopen(fname, "w");
    if (fp == NULL) { printf("Could not open file for writing.\n"); return; }
    for (Node *t = head; t != NULL; t = t->next)
        fprintf(fp, "%d|%s|%d|%d\n", t->id, t->name, t->age, t->priority);
    fclose(fp);
    printf("Saved %d patients to %s.\n", count, fname);
}

/* ====================== 11. Load from file ====================== */
void loadFromFile(void) {
    char fname[100], line[200], name[NAME_LEN];
    int id, age, pr, loaded = 0, skipped = 0;

    if (!readString("Enter file name to load: ", fname, sizeof fname)) { printf("Invalid file name.\n"); return; }
    FILE *fp = fopen(fname, "r");
    if (fp == NULL) { printf("File not found.\n"); return; }

    freeAll();                                   /* replace the current queue */
    while (fgets(line, sizeof line, fp)) {
        if (sscanf(line, "%d|%49[^|]|%d|%d", &id, name, &age, &pr) != 4 ||
            id <= 0 || age < 0 || age > 120 || pr < 1 || pr > 5 ||
            findNode(id) != NULL || count == MAX) { skipped++; continue; }
        Node *n = makeNode(id, name, age, pr);
        if (n == NULL) { skipped++; continue; }
        insertSorted(n);
        loaded++;
    }
    fclose(fp);
    printf("Loaded %d patients from %s (%d lines skipped).\n", loaded, fname, skipped);
}

/* ====================== 12. Demo data ====================== */
void loadDemo(void) {
    const char *names[] = {"Ravi", "Asha", "Meena", "Kiran", "Sneha", "Arjun"};
    int ages[] = {45, 30, 60, 22, 8, 70};
    int prio[] = {3, 1, 3, 5, 2, 1};
    int added = 0;
    for (int i = 0; i < 6; i++) {
        int id = 101 + i;
        if (count == MAX || findNode(id) != NULL) continue;
        Node *n = makeNode(id, names[i], ages[i], prio[i]);
        if (n == NULL) break;
        insertSorted(n);
        added++;
    }
    printf("Demo data loaded: %d patients added.\n", added);
}

/* ====================== main ====================== */
void printMenu(void) {
    printf("\n=== HOSPITAL EMERGENCY TRIAGE SYSTEM ===\n");
    printf(" 1. Register patient          8. Display by priority level\n");
    printf(" 2. Treat next patient        9. Statistics\n");
    printf(" 3. Peek next patient        10. Save queue to file\n");
    printf(" 4. Display queue            11. Load queue from file\n");
    printf(" 5. Search patient           12. Load demo data\n");
    printf(" 6. Remove patient           13. Exit\n");
    printf(" 7. Change patient priority\n");
}

int main(void) {
    int choice;
    for (;;) {
        printMenu();
        if (!readInt("Enter choice: ", &choice)) { printf("Invalid input. Enter a number.\n"); continue; }
        switch (choice) {
            case 1:  registerPatient(); break;
            case 2:  treatNext();       break;
            case 3:  peekNext();        break;
            case 4:  display();         break;
            case 5:  searchPatient();   break;
            case 6:  removePatient();   break;
            case 7:  changePriority();  break;
            case 8:  displayByLevel();  break;
            case 9:  statistics();      break;
            case 10: saveToFile();      break;
            case 11: loadFromFile();    break;
            case 12: loadDemo();        break;
            case 13: freeAll(); printf("Goodbye.\n"); return 0;
            default: printf("Invalid choice. Enter 1-13.\n");
        }
    }
}
