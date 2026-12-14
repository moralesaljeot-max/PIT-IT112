/* ============================================================
   WATER BILL TRACKER - PHASE 2
   Array of structs, records passed by pointer, -> operator,
   whole-struct swaps when sorting.
   ============================================================ */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define LEN 50

#define FIXED_CHARGE 5.00f
#define TIER1_LIMIT 10.0f
#define TIER2_LIMIT 20.0f
#define TIER3_LIMIT 30.0f
#define RATE1 2.50f
#define RATE2 3.25f
#define RATE3 4.00f
#define RATE4 5.50f

/* ---------------- THE STRUCT ---------------- */
struct Record {
    char  name[LEN];
    float prev;
    float curr;
    float bill;
};

struct Record records[MAX];     /* replaces the parallel arrays */
int n = 0;

/* ---------------- helpers ---------------- */
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';
}

void properCase(char *s) {
    int i, startOfWord = 1;
    for (i = 0; s[i] != '\0'; i++) {
        unsigned char c = (unsigned char)s[i];
        if (isalpha(c)) {
            s[i] = startOfWord ? (char)toupper(c) : (char)tolower(c);
            startOfWord = 0;
        } else {
            startOfWord = isspace(c) || c == '-' || c == '\'';
        }
    }
}

int readInt(const char *prompt, int *out) {
    char buf[LEN];
    printf("%s", prompt);
    readLine(buf, LEN);
    return sscanf(buf, "%d", out) == 1;
}

int readFloat(const char *prompt, float *out) {
    char buf[LEN];
    printf("%s", prompt);
    readLine(buf, LEN);
    return sscanf(buf, "%f", out) == 1;
}

int containsIgnoreCase(const char *hay, const char *needle) {
    char h[LEN], nd[LEN];
    int i;
    for (i = 0; hay[i] && i < LEN - 1; i++) h[i] = (char)tolower((unsigned char)hay[i]);
    h[i] = '\0';
    for (i = 0; needle[i] && i < LEN - 1; i++) nd[i] = (char)tolower((unsigned char)needle[i]);
    nd[i] = '\0';
    return strstr(h, nd) != NULL;
}

/* ---------------- billing ---------------- */
float computeBill(float prev, float curr) {
    float used  = curr - prev;
    float total = FIXED_CHARGE;
    if (used <= 0) return total;
    if (used <= TIER1_LIMIT) {
        total += used * RATE1;
    } else if (used <= TIER2_LIMIT) {
        total += TIER1_LIMIT * RATE1 + (used - TIER1_LIMIT) * RATE2;
    } else if (used <= TIER3_LIMIT) {
        total += TIER1_LIMIT * RATE1
               + (TIER2_LIMIT - TIER1_LIMIT) * RATE2
               + (used - TIER2_LIMIT) * RATE3;
    } else {
        total += TIER1_LIMIT * RATE1
               + (TIER2_LIMIT - TIER1_LIMIT) * RATE2
               + (TIER3_LIMIT - TIER2_LIMIT) * RATE3
               + (used - TIER3_LIMIT) * RATE4;
    }
    return total;
}

/* POINTER FUNCTION #1: modifies the caller's struct through -> */
void computeBillFor(struct Record *r) {
    r->bill = computeBill(r->prev, r->curr);
}

void showBrackets(void) {
    printf("\n  --- BILLING BRACKETS (progressive) ---\n");
    printf("  Fixed charge ................. %.2f\n", FIXED_CHARGE);
    printf("  First %.0f m3 ................. %.2f / m3\n", TIER1_LIMIT, RATE1);
    printf("  Next  %.0f m3 (%.0f-%.0f) ...... %.2f / m3\n",
           TIER2_LIMIT - TIER1_LIMIT, TIER1_LIMIT, TIER2_LIMIT, RATE2);
    printf("  Next  %.0f m3 (%.0f-%.0f) ...... %.2f / m3\n",
           TIER3_LIMIT - TIER2_LIMIT, TIER2_LIMIT, TIER3_LIMIT, RATE3);
    printf("  Above %.0f m3 ................ %.2f / m3\n", TIER3_LIMIT, RATE4);
}

/* ---------------- sample data ---------------- */
void loadSamples(void) {
    const char *sn[5] = { "maria santos", "juan dela cruz", "ana lopez",
                          "pedro ramirez", "liza garcia" };
    float sp[5] = { 120.0f, 340.0f,  88.0f, 500.0f, 210.0f };
    float sc[5] = { 135.0f, 372.0f,  95.0f, 545.0f, 218.0f };
    int i;
    for (i = 0; i < 5; i++) {
        strcpy(records[i].name, sn[i]);
        properCase(records[i].name);
        records[i].prev = sp[i];
        records[i].curr = sc[i];
        computeBillFor(&records[i]);        /* pointer call */
    }
    n = 5;
}

/* ---------------- display / search ---------------- */
void displayAll(const struct Record list[], int count) {
    int i;
    if (count == 0) { printf("  (no records)\n"); return; }
    printf("\n  %-4s %-24s %10s %10s %10s %10s\n",
           "#", "Account Name", "Previous", "Current", "Used", "Bill");
    printf("  -----------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        printf("  %-4d %-24s %10.2f %10.2f %10.2f %10.2f\n",
               i + 1, list[i].name, list[i].prev, list[i].curr,
               list[i].curr - list[i].prev, list[i].bill);
}

void searchByName(const struct Record list[], int count) {
    char q[LEN];
    int i, found = 0;
    if (count == 0) { printf("  (no records)\n"); return; }
    printf("  Search name (partial, case-insensitive): ");
    readLine(q, LEN);
    if (strlen(q) == 0) { printf("  ! Empty search.\n"); return; }
    printf("\n  %-4s %-24s %10s %10s %10s %10s\n",
           "#", "Account Name", "Previous", "Current", "Used", "Bill");
    printf("  -----------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        if (containsIgnoreCase(list[i].name, q)) {
            printf("  %-4d %-24s %10.2f %10.2f %10.2f %10.2f\n",
                   i + 1, list[i].name, list[i].prev, list[i].curr,
                   list[i].curr - list[i].prev, list[i].bill);
            found++;
        }
    }
    printf("  %d match(es).\n", found);
}

/* returns a pointer to a record, or NULL */
struct Record *findRecord(struct Record list[], int count, int index) {
    if (index < 0 || index >= count) return NULL;
    return &list[index];
}

/* ---------------- CRUD ---------------- */

/* POINTER FUNCTION #2: updates the caller's counter through int *count */
void addRecord(struct Record list[], int *count) {
    char nameBuf[LEN];
    float p, c;
    if (*count >= MAX) { printf("  ! Storage is full.\n"); return; }
    printf("  Account name: ");
    readLine(nameBuf, LEN);
    if (strlen(nameBuf) == 0) { printf("  ! Name cannot be empty.\n"); return; }
    properCase(nameBuf);
    if (!readFloat("  Previous reading (m3): ", &p)) { printf("  ! Invalid number.\n"); return; }
    if (!readFloat("  Current  reading (m3): ", &c)) { printf("  ! Invalid number.\n"); return; }
    if (p < 0 || c < 0) { printf("  ! Readings cannot be negative.\n"); return; }
    if (c < p)          { printf("  ! Current must be >= previous.\n"); return; }

    strcpy(list[*count].name, nameBuf);
    list[*count].prev = p;
    list[*count].curr = c;
    computeBillFor(&list[*count]);          /* pointer call */
    (*count)++;
    printf("  + Record added. Bill = %.2f\n", list[*count - 1].bill);
}

/* POINTER FUNCTION #3: record passed by pointer, uses -> */
void updateRecord(struct Record *r) {
    int field;
    char nameBuf[LEN];
    float v;
    printf("  Updating: %s\n", r->name);
    printf("  Fields: 1) Name  2) Previous  3) Current\n");
    if (!readInt("  Field to change: ", &field)) { printf("  ! Invalid.\n"); return; }
    switch (field) {
    case 1:
        printf("  New name: ");
        readLine(nameBuf, LEN);
        if (strlen(nameBuf) == 0) { printf("  ! Name cannot be empty.\n"); return; }
        properCase(nameBuf);
        strcpy(r->name, nameBuf);
        break;
    case 2:
        if (!readFloat("  New previous reading: ", &v) || v < 0) { printf("  ! Invalid.\n"); return; }
        if (v > r->curr) { printf("  ! Previous cannot exceed current.\n"); return; }
        r->prev = v;
        computeBillFor(r);
        break;
    case 3:
        if (!readFloat("  New current reading: ", &v) || v < 0) { printf("  ! Invalid.\n"); return; }
        if (v < r->prev) { printf("  ! Current cannot be below previous.\n"); return; }
        r->curr = v;
        computeBillFor(r);
        break;
    default:
        printf("  ! Invalid field.\n"); return;
    }
    printf("  * Record updated. New bill = %.2f\n", r->bill);
}

/* also changes the caller's counter through int *count */
void deleteRecord(struct Record list[], int *count) {
    int idx, i;
    if (*count == 0) { printf("  (no records)\n"); return; }
    displayAll(list, *count);
    if (!readInt("  Record number to delete: ", &idx)) { printf("  ! Invalid.\n"); return; }
    if (idx < 1 || idx > *count) { printf("  ! Out of range.\n"); return; }
    idx--;
    for (i = idx; i < *count - 1; i++)
        list[i] = list[i + 1];              /* whole-struct shift */
    (*count)--;
    printf("  - Record deleted.\n");
}

/* ---------------- sorting: whole structs are swapped ---------------- */
void sortByName(struct Record list[], int count) {
    int i, j;
    struct Record tmp;
    for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - 1 - i; j++)
            if (strcmp(list[j].name, list[j + 1].name) > 0) {
                tmp = list[j]; list[j] = list[j + 1]; list[j + 1] = tmp;
            }
    printf("  * Sorted by name (A-Z).\n");
}

void sortByBill(struct Record list[], int count) {
    int i, j;
    struct Record tmp;
    for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - 1 - i; j++)
            if (list[j].bill > list[j + 1].bill) {
                tmp = list[j]; list[j] = list[j + 1]; list[j + 1] = tmp;
            }
    printf("  * Sorted by bill (low to high).\n");
}

/* ---------------- main ---------------- */
int main(void) {
    int choice, idx;
    struct Record *p;
    loadSamples();
    do {
        printf("\n===== WATER BILL TRACKER (Phase 2) =====\n");
        printf(" 1. Add record\n");
        printf(" 2. Display all\n");
        printf(" 3. Update record\n");
        printf(" 4. Delete record\n");
        printf(" 5. Search by name\n");
        printf(" 6. Sort by name (A-Z)\n");
        printf(" 7. Sort by bill (low-high)\n");
        printf(" 8. Show bill brackets\n");
        printf(" 0. Exit\n");
        if (!readInt("Choice: ", &choice)) choice = -1;
        switch (choice) {
        case 1: addRecord(records, &n); break;
        case 2: displayAll(records, n); break;
        case 3:
            if (n == 0) { printf("  (no records)\n"); break; }
            displayAll(records, n);
            if (!readInt("  Record number to update: ", &idx)) { printf("  ! Invalid.\n"); break; }
            p = findRecord(records, n, idx - 1);
            if (p == NULL) { printf("  ! Out of range.\n"); break; }
            updateRecord(p);                /* pointer call */
            break;
        case 4: deleteRecord(records, &n); break;
        case 5: searchByName(records, n);  break;
        case 6: sortByName(records, n);    break;
        case 7: sortByBill(records, n);    break;
        case 8: showBrackets();            break;
        case 0: printf("Goodbye.\n");      break;
        default: printf("  ! Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}