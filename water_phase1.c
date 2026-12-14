/* ============================================================
   WATER BILL TRACKER - PHASE 1
   Parallel arrays + 2D char arrays. No structs, no pointers.
   ============================================================ */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100                 /* max records          */
#define LEN 50                  /* max text field length */

/* --- billing constants (no magic numbers) --- */
#define FIXED_CHARGE 5.00f
#define TIER1_LIMIT 10.0f
#define TIER2_LIMIT 20.0f
#define TIER3_LIMIT 30.0f
#define RATE1 2.50f
#define RATE2 3.25f
#define RATE3 4.00f
#define RATE4 5.50f

/* ---------------- parallel arrays ---------------- */
char  names[MAX][LEN];
float prevRead[MAX];
float currRead[MAX];
float bill[MAX];
int   n = 0;                    /* records in use */

/* ---------------- helpers ---------------- */

/* fgets + strip newline */
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';
}

/* "juan dela cruz" -> "Juan Dela Cruz"  (uses toupper/tolower/isalpha/isspace) */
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

/* case-insensitive partial match (uses tolower + strstr) */
int containsIgnoreCase(const char *hay, const char *needle) {
    char h[LEN], nd[LEN];
    int i;
    for (i = 0; hay[i] && i < LEN - 1; i++) h[i] = (char)tolower((unsigned char)hay[i]);
    h[i] = '\0';
    for (i = 0; needle[i] && i < LEN - 1; i++) nd[i] = (char)tolower((unsigned char)needle[i]);
    nd[i] = '\0';
    return strstr(h, nd) != NULL;
}

/* ---------------- SPECIAL FEATURE: bracket billing ---------------- */
float computeBill(float prev, float curr) {
    float used  = curr - prev;
    float total = FIXED_CHARGE;
    if (used <= 0) return total;
    if (used <= TIER1_LIMIT) {
        total += used * RATE1;
    } else if (used <= TIER2_LIMIT) {
        total += TIER1_LIMIT * RATE1
               + (used - TIER1_LIMIT) * RATE2;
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
        strcpy(names[i], sn[i]);
        properCase(names[i]);
        prevRead[i] = sp[i];
        currRead[i] = sc[i];
        bill[i]     = computeBill(sp[i], sc[i]);
    }
    n = 5;
}

/* ---------------- CRUD ---------------- */
void displayAll(void) {
    int i;
    if (n == 0) { printf("  (no records)\n"); return; }
    printf("\n  %-4s %-24s %10s %10s %10s %10s\n",
           "#", "Account Name", "Previous", "Current", "Used", "Bill");
    printf("  -----------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("  %-4d %-24s %10.2f %10.2f %10.2f %10.2f\n",
               i + 1, names[i], prevRead[i], currRead[i],
               currRead[i] - prevRead[i], bill[i]);
}

void addRecord(void) {
    char nameBuf[LEN];
    float p, c;
    if (n >= MAX) { printf("  ! Storage is full.\n"); return; }
    printf("  Account name: ");
    readLine(nameBuf, LEN);
    if (strlen(nameBuf) == 0) { printf("  ! Name cannot be empty.\n"); return; }
    properCase(nameBuf);
    if (!readFloat("  Previous reading (m3): ", &p)) { printf("  ! Invalid number.\n"); return; }
    if (!readFloat("  Current  reading (m3): ", &c)) { printf("  ! Invalid number.\n"); return; }
    if (p < 0 || c < 0)  { printf("  ! Readings cannot be negative.\n"); return; }
    if (c < p)           { printf("  ! Current must be >= previous.\n"); return; }

    strcpy(names[n], nameBuf);
    prevRead[n] = p;
    currRead[n] = c;
    bill[n]     = computeBill(p, c);
    n++;
    printf("  + Record added. Bill = %.2f\n", bill[n - 1]);
}

void updateRecord(void) {
    int idx, field;
    char nameBuf[LEN];
    float v;
    if (n == 0) { printf("  (no records)\n"); return; }
    displayAll();
    if (!readInt("  Record number to update: ", &idx)) { printf("  ! Invalid.\n"); return; }
    if (idx < 1 || idx > n) { printf("  ! Out of range.\n"); return; }
    idx--;
    printf("  Fields: 1) Name  2) Previous  3) Current\n");
    if (!readInt("  Field to change: ", &field)) { printf("  ! Invalid.\n"); return; }
    switch (field) {
    case 1:
        printf("  New name: ");
        readLine(nameBuf, LEN);
        if (strlen(nameBuf) == 0) { printf("  ! Name cannot be empty.\n"); return; }
        properCase(nameBuf);
        strcpy(names[idx], nameBuf);
        break;
    case 2:
        if (!readFloat("  New previous reading: ", &v) || v < 0) { printf("  ! Invalid.\n"); return; }
        if (v > currRead[idx]) { printf("  ! Previous cannot exceed current.\n"); return; }
        prevRead[idx] = v;
        bill[idx] = computeBill(prevRead[idx], currRead[idx]);
        break;
    case 3:
        if (!readFloat("  New current reading: ", &v) || v < 0) { printf("  ! Invalid.\n"); return; }
        if (v < prevRead[idx]) { printf("  ! Current cannot be below previous.\n"); return; }
        currRead[idx] = v;
        bill[idx] = computeBill(prevRead[idx], currRead[idx]);
        break;
    default:
        printf("  ! Invalid field.\n"); return;
    }
    printf("  * Record updated.\n");
}

void deleteRecord(void) {
    int idx, i;
    if (n == 0) { printf("  (no records)\n"); return; }
    displayAll();
    if (!readInt("  Record number to delete: ", &idx)) { printf("  ! Invalid.\n"); return; }
    if (idx < 1 || idx > n) { printf("  ! Out of range.\n"); return; }
    idx--;
    for (i = idx; i < n - 1; i++) {          /* shift everything left */
        strcpy(names[i], names[i + 1]);
        prevRead[i] = prevRead[i + 1];
        currRead[i] = currRead[i + 1];
        bill[i]     = bill[i + 1];
    }
    n--;
    printf("  - Record deleted.\n");
}

void searchByName(void) {
    char q[LEN];
    int i, found = 0;
    if (n == 0) { printf("  (no records)\n"); return; }
    printf("  Search name (partial, case-insensitive): ");
    readLine(q, LEN);
    if (strlen(q) == 0) { printf("  ! Empty search.\n"); return; }
    printf("\n  %-4s %-24s %10s %10s %10s %10s\n",
           "#", "Account Name", "Previous", "Current", "Used", "Bill");
    printf("  -----------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        if (containsIgnoreCase(names[i], q)) {
            printf("  %-4d %-24s %10.2f %10.2f %10.2f %10.2f\n",
                   i + 1, names[i], prevRead[i], currRead[i],
                   currRead[i] - prevRead[i], bill[i]);
            found++;
        }
    }
    printf("  %d match(es).\n", found);
}

/* ---------------- sorting (parallel arrays stay paired) ---------------- */
void sortByName(void) {
    int i, j;
    char tmpName[LEN];
    float t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (strcmp(names[j], names[j + 1]) > 0) {
                strcpy(tmpName, names[j]); strcpy(names[j], names[j + 1]); strcpy(names[j + 1], tmpName);
                t = prevRead[j]; prevRead[j] = prevRead[j + 1]; prevRead[j + 1] = t;
                t = currRead[j]; currRead[j] = currRead[j + 1]; currRead[j + 1] = t;
                t = bill[j];     bill[j]     = bill[j + 1];     bill[j + 1]     = t;
            }
    printf("  * Sorted by name (A-Z).\n");
}

void sortByBill(void) {
    int i, j;
    char tmpName[LEN];
    float t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (bill[j] > bill[j + 1]) {
                strcpy(tmpName, names[j]); strcpy(names[j], names[j + 1]); strcpy(names[j + 1], tmpName);
                t = prevRead[j]; prevRead[j] = prevRead[j + 1]; prevRead[j + 1] = t;
                t = currRead[j]; currRead[j] = currRead[j + 1]; currRead[j + 1] = t;
                t = bill[j];     bill[j]     = bill[j + 1];     bill[j + 1]     = t;
            }
    printf("  * Sorted by bill (low to high).\n");
}

/* ---------------- main ---------------- */
int main(void) {
    int choice;
    loadSamples();
    do {
        printf("\n===== WATER BILL TRACKER (Phase 1) =====\n");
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
        case 1: addRecord();     break;
        case 2: displayAll();    break;
        case 3: updateRecord();  break;
        case 4: deleteRecord();  break;
        case 5: searchByName();  break;
        case 6: sortByName();    break;
        case 7: sortByBill();    break;
        case 8: showBrackets();  break;
        case 0: printf("Goodbye.\n"); break;
        default: printf("  ! Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}