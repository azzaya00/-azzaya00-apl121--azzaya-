/* APL121 Bie daalt No2 - Student GPA system (Oyutny dungiin sistem) */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STU 100
#define MAX_CRS 5
#define DB_FILE "data/students.txt"

typedef struct {
    int id;
    char name[50];
    int cnt;                  /* number of courses */
    int score[MAX_CRS];       /* 0..100 */
    int credit[MAX_CRS];      /* 1..6 */
    double gpa;
} Student;

/* ---------- prototypes ---------- */
int    readInt(const char *msg, int lo, int hi);
double calcWeighted(const Student *s, int i);   /* recursive */
void   updateGpa(Student *s);
void   addStudent(Student arr[], int *n);
int    findById(const Student arr[], int n, int id);
void   sortByGpa(Student arr[], int n);
void   printTranscript(const Student *s);
void   printAll(const Student arr[], int n);
void   loadFile(Student arr[], int *n);
void   saveFile(const Student arr[], int n);

/* Safe integer input: re-asks until a valid number in [lo, hi]. */
int readInt(const char *msg, int lo, int hi) {
    char buf[64];
    int v;
    char extra;
    for (;;) {
        printf("%s", msg);
        if (!fgets(buf, sizeof buf, stdin)) return lo;   /* EOF */
        if (sscanf(buf, "%d %c", &v, &extra) == 1 && v >= lo && v <= hi)
            return v;
        printf("  Buruu utga! (%d..%d) dahin oruul.\n", lo, hi);
    }
}

static double gradePoint(int score) {
    if (score >= 90) return 4.0;
    if (score >= 80) return 3.0;
    if (score >= 70) return 2.0;
    if (score >= 60) return 1.0;
    return 0.0;
}

/* Recursive: sum of gradePoint*credit from course i to the end. */
double calcWeighted(const Student *s, int i) {
    if (i >= s->cnt) return 0.0;
    return gradePoint(s->score[i]) * s->credit[i] + calcWeighted(s, i + 1);
}

/* Modifies the struct through a pointer. */
void updateGpa(Student *s) {
    int i, totalCredit = 0;
    for (i = 0; i < s->cnt; i++) totalCredit += s->credit[i];
    s->gpa = totalCredit ? calcWeighted(s, 0) / totalCredit : 0.0;
}

void addStudent(Student arr[], int *n) {
    Student s;
    int i;
    if (*n >= MAX_STU) { printf("Sanamj duusan!\n"); return; }
    s.id = readInt("ID (1..999999): ", 1, 999999);
    if (findById(arr, *n, s.id) != -1) { printf("Ene ID burtgegdsen!\n"); return; }
    printf("Ner: ");
    if (!fgets(s.name, sizeof s.name, stdin)) return;
    s.name[strcspn(s.name, "\n")] = '\0';
    if (strlen(s.name) == 0) strcpy(s.name, "Unknown");
    s.cnt = readInt("Hicheeliin too (1..5): ", 1, MAX_CRS);
    for (i = 0; i < s.cnt; i++) {
        printf("-- Hicheel %d --\n", i + 1);
        s.score[i]  = readInt("  Onoo (0..100): ", 0, 100);
        s.credit[i] = readInt("  Kredit (1..6): ", 1, 6);
    }
    updateGpa(&s);
    arr[(*n)++] = s;
    printf("Nemegdlee. GPA = %.2f\n", s.gpa);
}

/* Linear search by ID. Returns index or -1. */
int findById(const Student arr[], int n, int id) {
    int i;
    for (i = 0; i < n; i++)
        if (arr[i].id == id) return i;
    return -1;
}

/* Bubble sort, highest GPA first. */
void sortByGpa(Student arr[], int n) {
    int i, j;
    Student tmp;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (arr[j].gpa < arr[j + 1].gpa) {
                tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
            }
}

void printTranscript(const Student *s) {
    int i;
    printf("\n=== Dungiin huudas ===\nID: %d | Ner: %s\n", s->id, s->name);
    for (i = 0; i < s->cnt; i++)
        printf("  Hicheel %d: onoo %3d, kredit %d, pointer %.1f\n",
               i + 1, s->score[i], s->credit[i], gradePoint(s->score[i]));
    printf("GPA: %.2f\n", s->gpa);
}

void printAll(const Student arr[], int n) {
    int i;
    if (n == 0) { printf("Jagsaalt hooson.\n"); return; }
    printf("\n%-4s %-8s %-25s %s\n", "No", "ID", "Ner", "GPA");
    for (i = 0; i < n; i++)
        printf("%-4d %-8d %-25s %.2f\n", i + 1, arr[i].id, arr[i].name, arr[i].gpa);
}

/* Load at startup. A missing file is not an error. */
void loadFile(Student arr[], int *n) {
    FILE *f = fopen(DB_FILE, "r");
    Student s;
    int i, ok;
    if (!f) return;
    while (*n < MAX_STU &&
           fscanf(f, "%d;%49[^;];%d", &s.id, s.name, &s.cnt) == 3) {
        ok = (s.cnt >= 1 && s.cnt <= MAX_CRS);
        for (i = 0; ok && i < s.cnt; i++)
            ok = (fscanf(f, " %d %d", &s.score[i], &s.credit[i]) == 2);
        if (!ok) break;
        updateGpa(&s);
        arr[(*n)++] = s;
    }
    fclose(f);
}

/* Save on exit. */
void saveFile(const Student arr[], int n) {
    FILE *f = fopen(DB_FILE, "w");
    int i, j;
    if (!f) { printf("Fail hadgalj chadsangui!\n"); return; }
    for (i = 0; i < n; i++) {
        fprintf(f, "%d;%s;%d", arr[i].id, arr[i].name, arr[i].cnt);
        for (j = 0; j < arr[i].cnt; j++)
            fprintf(f, " %d %d", arr[i].score[j], arr[i].credit[j]);
        fprintf(f, "\n");
    }
    fclose(f);
}

int main(void) {
    Student stu[MAX_STU];
    int n = 0, choice, idx;
    loadFile(stu, &n);
    do {
        printf("\n1.Nemeh 2.Jagsaalt 3.ID-aar haih 4.GPA-aar erembelekh 0.Garah\n");
        choice = readInt("Songolt: ", 0, 4);
        switch (choice) {
        case 1: addStudent(stu, &n); break;
        case 2: printAll(stu, n); break;
        case 3:
            idx = findById(stu, n, readInt("ID: ", 1, 999999));
            if (idx >= 0) printTranscript(&stu[idx]);
            else printf("Oldsongui.\n");
            break;
        case 4: sortByGpa(stu, n); printAll(stu, n); break;
        case 0: saveFile(stu, n); printf("Bayartai!\n"); break;
        }
    } while (choice != 0);
    return 0;
}
