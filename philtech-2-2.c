// philtech_merged_attendance.c
// PHILTECH SCHOOL MANAGEMENT (final merged + attendance for BSCS)
// Save as UTF-8 (without BOM). Recommended console font: Consolas or Lucida Console.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <ctype.h>
#include <stdarg.h>

#define CONSOLE_WIDTH 80
#define BOX_WIDTH 62
#define MAX_LINE 1024
#define FIELD_LEN 128

#define PAGE_SIZE 10

/* ============================================================
   UI / BOX / TABLE FUNCTION PROTOTYPES
   ============================================================ */

/* layout */
int box_pad(void);
void print_padding(int n);

/* box drawing */
void draw_box_top(void);
void draw_box_bottom(void);
void draw_box_centered_text(const char *s);

/* text helpers */
void center_println(const char *s);
void trim_newline(char *s);
void trim_whitespace(char *s);
void normalize_ascii(char *s)
{
    /* do nothing */
}

/* admin tables */
void admin_draw_table_header(const char *title,
                             const char *col1, int w1,
                             const char *col2, int w2,
                             const char *col3, int w3,
                             const char *col4, int w4);

void admin_draw_table_row(int w1, const char *c1,
                          int w2, const char *c2,
                          int w3, const char *c3,
                          int w4, const char *c4);

void admin_draw_table_footer(int total_width);
void admin_draw_paginated_footer(int page, int total_pages);

/* ===== PROTOTYPES ===== */
void display_class_attendance_box(
    const char *program,
    const char *subject_code,
    const char *subject_name,
    const char *instructor,
    const char *course_year,
    const char *section,
    const char *date,
    const char *filename
);


const char *ACCOUNTS_FILE = "accounts.csv";
const char *STUDENT_RECORDS_FILE = "student_records.csv";
const char *PRIVATE_REQUESTS_FILE = "private_requests.csv";
const char *CLASSLIST_BSCS_FILE = "classlist_bscs.csv";
const char *ATTENDANCE_BSCS_FILE = "attendance_bscs.csv";

typedef struct {
    char label[64];
    char *buf;
    size_t buflen;
    int mask;
} FieldDesc;

void view_profile_c(const char*);
void edit_profile_c(const char*);
void change_password_c(const char*);

/* === REGISTRAR PROTOTYPES === */
void registrar_menu_c(const char *username);

void registrar_attendance_menu(const char *username);
void registrar_view_class_attendance(void);
void registrar_input_teacher_attendance(void);
void registrar_student_records_menu(void);
void registrar_view_my_attendance(const char *username);
void teacher_view_schedule(void);

/* ===== ADMIN TABLE / PAGINATION PROTOTYPES ===== */
void admin_draw_table_header(const char *title,
                             const char *col1, int w1,
                             const char *col2, int w2,
                             const char *col3, int w3,
                             const char *col4, int w4);

void admin_draw_table_row(int w1, const char *c1,
                          int w2, const char *c2,
                          int w3, const char *c3,
                          int w4, const char *c4);

void admin_draw_table_footer(int total_width);

/* pagination */
void admin_draw_paginated_footer(int page, int total_pages);

void show_btvted_schedule(void);
void online_enrollment_full(const char *username);

void mission_vision_screen();

void request_menu(const char *username, const char *role);
void save_request(const char *username, const char *role, const char *type);

const char *CLASSLIST_BTVTED_FILE = "classlist_btvted.csv";
const char *ATTENDANCE_BTVTED_FILE = "attendance_btvted.csv";

const char *CLASSLIST_BSOA_FILE = "classlist_bsoa.csv";
const char *ATTENDANCE_BSOA_FILE = "attendance_bsoa.csv";

// === Profile System Prototypes ===
void student_profile_menu_c(const char *username, const char *program);

int edit_fields_in_box(const char *title, FieldDesc *fields, int count);

/* === Teacher prototypes === */
void teacher_menu_c(const char *username, const char *program);
void teacher_attendance_menu(const char *username, const char *program);
void teacher_view_my_attendance(const char *username, const char *program);
void teacher_mark_student_attendance(void);
void view_profile_c(const char *username);
void edit_profile_c(const char *username);
void change_password_c(const char *username);
int delete_account_c(const char *username);   // returns 1 if deleted
void sign_out_c();                            // returns to main menu

// === Attendance prototypes (BSCS) ===
void init_classlist_if_missing(void);
char **load_classlist(int *out_count);
void free_classlist(char **arr, int count);
int save_classlist(char **arr, int count);
void view_classlist_bscs(void);
void edit_classlist_bscs(void);
void mark_attendance_bscs(void);

/* === ADMIN PROTOTYPES === */
void admin_menu_c(const char *username);
void admin_manage_accounts(void);
void admin_view_all_attendance(void);
void admin_view_student_records(void);
void admin_view_all_schedules(void);

void display_class_attendance_box(
    const char *program,
    const char *subject_code,
    const char *subject_name,
    const char *instructor,
    const char *course_year,
    const char *section,
    const char *date,
    const char *filename
);

typedef struct {
    char firstname[FIELD_LEN];
    char lastname[FIELD_LEN];
    char username[FIELD_LEN];
    char password[FIELD_LEN];
    char role[FIELD_LEN];
    char program[FIELD_LEN];
    char email[FIELD_LEN];
    char contact[FIELD_LEN];
} Account;


/* ---------- Utilities ---------- */
void clearScreen(void) { system("cls"); }
void set_console_theme(void) { system("color 3E"); }

void enable_utf8_console(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

void print_padding(int n) { for (int i = 0; i < n; ++i) putchar(' '); }

/* ================= ADMIN TABLE HELPERS ================= */

void admin_draw_table_header(const char *title,
                             const char *col1, int w1,
                             const char *col2, int w2,
                             const char *col3, int w3,
                             const char *col4, int w4) {
    int pad = box_pad();

    clearScreen();
    draw_box_top();
    draw_box_centered_text(title);
    draw_box_bottom();
    printf("\n");

    print_padding(pad);
    printf("╔");
    for (int i = 0; i < w1 + w2 + w3 + w4 + 13; i++) printf("═");
    printf("╗\n");

    print_padding(pad);
    printf("║ %-*s │ %-*s │ %-*s │ %-*s ║\n",
           w1, col1, w2, col2, w3, col3, w4, col4);

    print_padding(pad);
    printf("╠");
    for (int i = 0; i < w1 + w2 + w3 + w4 + 13; i++) printf("═");
    printf("╣\n");
}

void admin_draw_table_row(int w1, const char *c1,
                          int w2, const char *c2,
                          int w3, const char *c3,
                          int w4, const char *c4) {
    int pad = box_pad();
    print_padding(pad);
    printf("║ %-*s │ %-*s │ %-*s │ %-*s ║\n",
           w1, c1, w2, c2, w3, c3, w4, c4);
}

void admin_draw_table_footer(int total_width) {
    int pad = box_pad();
    print_padding(pad);
    printf("╚");
    for (int i = 0; i < total_width; i++) printf("═");
    printf("╝\n");

    printf("\n");
    center_println("Press any key to return...");
    _getch();
}
void admin_draw_paginated_footer(int page, int total_pages) {
    int pad = box_pad();
    print_padding(pad);
    printf("╚════════════════════════════════════════════════════════════╝\n");

    printf("\n");
    char info[128];
    snprintf(info, sizeof(info),
             "[P] Previous  |  Page %d of %d  |  [N] Next  |  [Q] Quit",
             page + 1, total_pages);
    center_println(info);
}

void center_println(const char *s) {
    int w = CONSOLE_WIDTH;
    int pad = (w - (int)strlen(s)) / 2;
    if (pad < 0) pad = 0;
    print_padding(pad);
    printf("%s\n", s);
}

void trim_newline(char *s) {
    if (!s) return;
    size_t L = strlen(s);
    while (L > 0 && (s[L-1] == '\n' || s[L-1] == '\r')) { s[L-1] = '\0'; L--; }
}

/* Trim leading & trailing whitespace (in-place). */
void trim_whitespace(char *s) {
    if (!s) return;
    char *start = s;
    while (*start && isspace((unsigned char)*start)) start++;
    if (start != s) memmove(s, start, strlen(start) + 1);
    size_t L = strlen(s);
    while (L > 0 && isspace((unsigned char)s[L-1])) { s[L-1] = '\0'; L--; }
}

void timestamp_now(char *out, size_t n) {
    time_t t = time(NULL);
    struct tm *tm_ptr = localtime(&t);
    if (tm_ptr) strftime(out, n, "%Y-%m-%d %H:%M:%S", tm_ptr);
    else snprintf(out, n, "1970-01-01 00:00:00");
}

void ensure_file(const char *fname, const char *header) {
    FILE *f = fopen(fname, "r");
    if (!f) {
        FILE *o = fopen(fname, "w");
        if (o) {
            if (header && header[0]) fprintf(o, "%s\n", header);
            fclose(o);
        }
    } else fclose(f);
}

/* ---------- Box drawing (thick) ---------- */
int box_pad(void) { int pad = (CONSOLE_WIDTH - BOX_WIDTH) / 2; return pad < 0 ? 0 : pad; }

void draw_box_top(void) {
    int pad = box_pad();
    print_padding(pad); printf("╔");
    for (int i = 0; i < BOX_WIDTH-2; ++i) printf("═");
    printf("╗\n");
}
void draw_box_bottom(void) {
    int pad = box_pad();
    print_padding(pad); printf("╚");
    for (int i = 0; i < BOX_WIDTH-2; ++i) printf("═");
    printf("╝\n");
}
void draw_box_centered_text(const char *s) {
    int pad = box_pad();
    int inner = BOX_WIDTH - 2;
    int left = (inner - (int)strlen(s)) / 2;
    if (left < 0) left = 0;
    print_padding(pad); printf("║");
    for (int i = 0; i < left; ++i) putchar(' ');
    printf("%s", s);
    int right = inner - left - (int)strlen(s);
    for (int i = 0; i < right; ++i) putchar(' ');
    printf("║\n");
}
void draw_box_item(const char *s) {
    int pad = box_pad();
    int inner = BOX_WIDTH - 2;
    print_padding(pad); printf("║ ");
    int len = (int)strlen(s);
    printf("%s", s);
    int used = 2 + len;
    int rest = inner - used;
    if (rest < 0) rest = 0;
    for (int i = 0; i < rest; ++i) putchar(' ');
    printf(" ║\n");
}

/* ---------- CSV helpers ---------- */
Account *load_accounts(int *out_count) {
    ensure_file(ACCOUNTS_FILE, "firstname,lastname,username,password,role,program,email,contact");
    FILE *f = fopen(ACCOUNTS_FILE, "r");
    if (!f) { *out_count = 0; return NULL; }
    char line[MAX_LINE];
    if (!fgets(line, sizeof(line), f)) { fclose(f); *out_count = 0; return NULL; }
    Account *arr = NULL; int cap = 0, cnt = 0;
    while (fgets(line, sizeof(line), f)) {
        trim_newline(line);
        if (!line[0]) continue;
        Account a; memset(&a, 0, sizeof(a));
        char tmp[MAX_LINE]; strncpy(tmp, line, sizeof(tmp)-1); tmp[sizeof(tmp)-1]=0;
        char *tok = strtok(tmp, ","); if (tok) strncpy(a.firstname, tok, FIELD_LEN-1);
        tok = strtok(NULL, ","); if (tok) strncpy(a.lastname, tok, FIELD_LEN-1);
        tok = strtok(NULL, ","); if (tok) strncpy(a.username, tok, FIELD_LEN-1);
        tok = strtok(NULL, ","); if (tok) strncpy(a.password, tok, FIELD_LEN-1);
        tok = strtok(NULL, ","); if (tok) strncpy(a.role, tok, FIELD_LEN-1);
        tok = strtok(NULL, ","); if (tok) strncpy(a.program, tok, FIELD_LEN-1);
        tok = strtok(NULL, ","); if (tok) strncpy(a.email, tok, FIELD_LEN-1);
        tok = strtok(NULL, ","); if (tok) strncpy(a.contact, tok, FIELD_LEN-1);
        if (cnt + 1 > cap) { cap = cap ? cap * 2 : 8; arr = realloc(arr, cap * sizeof(Account)); }
        arr[cnt++] = a;
    }
    fclose(f); *out_count = cnt; return arr;
}

int save_all_accounts(Account *arr, int count) {
    FILE *f = fopen(ACCOUNTS_FILE, "w"); if (!f) return 0;
    fprintf(f, "firstname,lastname,username,password,role,program,email,contact\n");
    for (int i = 0; i < count; ++i)
        fprintf(f, "%s,%s,%s,%s,%s,%s,%s,%s\n",
            arr[i].firstname, arr[i].lastname, arr[i].username, arr[i].password,
            arr[i].role, arr[i].program, arr[i].email, arr[i].contact);
    fclose(f); return 1;
}

int append_account(const Account *a) {
    FILE *f = fopen(ACCOUNTS_FILE, "a"); if (!f) return 0;
    fprintf(f, "%s,%s,%s,%s,%s,%s,%s,%s\n",
        a->firstname, a->lastname, a->username, a->password,
        a->role, a->program, a->email, a->contact);
    fclose(f); return 1;
}

int username_exists(const char *username) {
    int cnt = 0; Account *arr = load_accounts(&cnt);
    int found = 0;
    for (int i = 0; i < cnt; ++i) if (strcmp(arr[i].username, username) == 0) { found = 1; break; }
    free(arr); return found;
}

int validate_login(const char *username, const char *password, Account *outAcc) {
    int cnt = 0; Account *arr = load_accounts(&cnt);
    int ok = 0;
    for (int i = 0; i < cnt; ++i) {
        if (strcmp(arr[i].username, username) == 0 && strcmp(arr[i].password, password) == 0) {
            if (outAcc) *outAcc = arr[i];
            ok = 1; break;
        }
    }
    free(arr); return ok;
}

/* ---------- Attendance / schedule / records ---------- */

void attendance_filename_for_program(const char *program, char *out, size_t n) { snprintf(out, n, "attendance_%s.csv", program); }
void schedules_filename_for_scope(const char *scope, char *out, size_t n) { snprintf(out, n, "schedules_%s.csv", scope); }

int record_attendance_c(const char *role,
                        const char *username,
                        const char *type)
{
    FILE *fp;

    if (strcmp(role, "registrar") == 0)
        fp = fopen("attendance_registrar.csv", "a");
    else if (strcmp(role, "teacher") == 0)
        fp = fopen("attendance_teacher.csv", "a");
    else
        return 0;

    if (!fp) return 0;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    fprintf(fp, "%s,%04d-%02d-%02d %02d:%02d:%02d,%s\n",
            username,
            t->tm_year + 1900,
            t->tm_mon + 1,
            t->tm_mday,
            t->tm_hour,
            t->tm_min,
            t->tm_sec,
            type);

    fclose(fp);
    return 1;
}


int save_schedule_c(const char *username, const char *scope, const char *schedule) {
    if (!username || !scope || !schedule) return 0;
    char fname[512]; snprintf(fname, sizeof(fname), "schedules_%s.csv", scope);
    FILE *f = fopen(fname, "a"); if (!f) return 0;
    char ts[64]; timestamp_now(ts, sizeof(ts));
    fprintf(f, "%s,%s,%s\n", username, schedule, ts);
    fclose(f); return 1;
}

int append_student_record_c(const char *username, const char *program, const char *status, const char *balance) {
    FILE *f = fopen(STUDENT_RECORDS_FILE, "a"); if (!f) return 0;
    fprintf(f, "%s,%s,%s,%s\n", username, program, status, balance);
    fclose(f); return 1;
}




void show_file_centered(const char *title, const char *fname) {
    clearScreen();
    draw_box_top(); draw_box_centered_text(title); draw_box_bottom();
    printf("\n");
    FILE *f = fopen(fname, "r");
    if (!f) { center_println("No records found."); printf("\nPress Enter..."); getchar(); return; }
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), f)) { trim_newline(line); center_println(line); }
    fclose(f);
    printf("\nPress Enter..."); getchar();
}

/* ---------- Validation ---------- */
int is_digits_only(const char *s) {
    if (!s || !s[0]) return 0;
    for (const char *p = s; *p; ++p) if (!isdigit((unsigned char)*p)) return 0;
    return 1;
}

/* ---------- In-box editing (thick centered) ---------- */

int edit_fields_in_box(const char *title, FieldDesc *fields, int field_count) {
    for (int i = 0; i < field_count; ++i) {
        if (!fields[i].buf) { fields[i].buf = malloc(1); fields[i].buf[0] = '\0'; fields[i].buflen = 1; }
    }
    int active = 0;
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("PHILTECH SCHOOL MANAGEMENT"); draw_box_centered_text(title); draw_box_bottom();
        printf("\n");
        draw_box_top(); draw_box_centered_text("Instructions: Enter=Next | ESC=Cancel | Backspace=Delete"); draw_box_bottom();
        printf("\n");
        draw_box_top();
        for (int i = 0; i < field_count; ++i) {
            char content[MAX_LINE];
            if (fields[i].mask) {
                size_t L = strlen(fields[i].buf);
                char stars[FIELD_LEN];
                for (size_t k = 0; k < L && k < FIELD_LEN-1; ++k) stars[k] = '*';
                stars[L < FIELD_LEN-1 ? L : FIELD_LEN-1] = '\0';
                snprintf(content, sizeof(content), "%s: %s", fields[i].label, stars);
            } else {
                snprintf(content, sizeof(content), "%s: %s", fields[i].label, fields[i].buf);
            }
            if (i == active) {
                if (fields[i].mask) {
                    size_t L = strlen(fields[i].buf);
                    char temp[FIELD_LEN*2];
                    int visible = (int)L;
                    for (int k=0;k<visible && k < FIELD_LEN-1;++k) temp[k]='*';
                    temp[visible < FIELD_LEN-1 ? visible : FIELD_LEN-1] = '\0';
                    snprintf(content, sizeof(content), "%s: %s_", fields[i].label, temp);
                } else {
                    snprintf(content, sizeof(content), "%s: %s_", fields[i].label, fields[i].buf);
                }
            }
            draw_box_item(content);
        }
        draw_box_bottom();

        int c = _getch();
        if (c == 27) return 0; /* ESC */
        if (c == 13) { if (active + 1 < field_count) active++; else return 1; continue; }
        if (c == 8) { size_t L = strlen(fields[active].buf); if (L > 0) fields[active].buf[L - 1] = '\0'; continue; }
        if (c >= 32 && c <= 126) {
            size_t L = strlen(fields[active].buf);
            if (L + 1 < fields[active].buflen) { fields[active].buf[L] = (char)c; fields[active].buf[L+1] = '\0'; }
            else { char *nb = realloc(fields[active].buf, fields[active].buflen + 64); if (nb) { fields[active].buf = nb; fields[active].buflen += 64; fields[active].buf[L] = (char)c; fields[active].buf[L+1] = '\0'; } }
        }
    }
}

/* ---------- Loading screen (fixed alignment) ---------- */
void loading_screen(void) {
    int pad = box_pad();
    int inner = BOX_WIDTH - 2;
    int bar_width = inner - 6;
    if (bar_width < 10) bar_width = 10;

    for (int progress = 0; progress <= 100; progress += 5) {
        clearScreen();
        print_padding(pad); printf("╔"); for (int i = 0; i < BOX_WIDTH - 2; ++i) printf("═"); printf("╗\n");
        draw_box_centered_text("Loading PHILTECH...");
        print_padding(pad); printf("║  [");
        int fill = (progress * bar_width) / 100;
        for (int i = 0; i < fill; ++i) printf("█");
        for (int i = fill; i < bar_width; ++i) printf("░");
        printf("]  ║\n");
        char pct[16]; snprintf(pct, sizeof(pct), "%d%%", progress);
        draw_box_centered_text(pct);
        print_padding(pad); printf("╚"); for (int i = 0; i < BOX_WIDTH - 2; ++i) printf("═"); printf("╝\n");
        Sleep(60);
    }
}

/* ---------- Classlist (BSCS) helpers ---------- */

/* If the classlist file doesn't exist or is empty, create and populate with master list. */
void init_classlist_if_missing(void) {
    FILE *f = fopen(CLASSLIST_BSCS_FILE, "r");
    if (f) {
        char buf[16];
        if (fgets(buf, sizeof(buf), f) != NULL) {
            /* file exists and non-empty */
            fclose(f);
            return;
        }
        fclose(f);
    }
    /* create and write master list */
    FILE *o = fopen(CLASSLIST_BSCS_FILE, "w");
    if (!o) return;
    fprintf(o, "Abaño, Shawn Rovic P.\n");
    fprintf(o, "Abiguela, Rayban N.\n");
    fprintf(o, "Cadile, Bench Josh M.\n");
    fprintf(o, "Cortes, Marry Joy L.\n");
    fprintf(o, "Cuevas, Cyrus Niel M.\n");
    fprintf(o, "Daluz, Ma. Kate Jasmin P.\n");
    fprintf(o, "Falcon, Karl Anthony V.\n");
    fprintf(o, "Labagala, Trisha Mae C.\n");
    fprintf(o, "Lacuarin, Cyrus M.\n");
    fprintf(o, "Loredo, Clarence C.\n");
    fprintf(o, "Lorica, Joseph P.\n");
    fprintf(o, "Novicio, Aceson L. (DROPPED)\n");
    fprintf(o, "Quirante, Izeus Jake E.\n");
    fprintf(o, "Samillano, Edrian P.\n");
    fprintf(o, "Verdoquillo, Lemuel H.\n");
    fclose(o);
}

/* Load classlist into dynamically allocated array of strings.
   Returns char** (array of pointers). Caller must call free_classlist(). */
char **load_classlist(int *out_count) {
    init_classlist_if_missing();
    FILE *f = fopen(CLASSLIST_BSCS_FILE, "r");
    if (!f) { *out_count = 0; return NULL; }
    char line[MAX_LINE];
    char **arr = NULL; int cap = 0, cnt = 0;
    while (fgets(line, sizeof(line), f)) {
        trim_newline(line);
        trim_whitespace(line);
        if (!line[0]) continue;
        if (cnt + 1 > cap) { cap = cap ? cap * 2 : 8; arr = realloc(arr, cap * sizeof(char*)); }
        arr[cnt] = malloc(strlen(line) + 1);
        strcpy(arr[cnt], line);
        cnt++;
    }
    fclose(f);
    *out_count = cnt;
    return arr;
}

void free_classlist(char **arr, int count) {
    if (!arr) return;
    for (int i = 0; i < count; ++i) free(arr[i]);
    free(arr);
}

/* Save classlist array back to file (one name per line) */
int save_classlist(char **arr, int count) {
    FILE *f = fopen(CLASSLIST_BSCS_FILE, "w");
    if (!f) return 0;
    for (int i = 0; i < count; ++i) {
        fprintf(f, "%s\n", arr[i]);
    }
    fclose(f);
    return 1;
}

/* ---------- View Class List (grid) ---------- */
void view_classlist_bscs(void)
{
    int cnt = 0;
    char **list = load_classlist(&cnt);

    clearScreen();
    draw_box_top();
    draw_box_centered_text("BSCS - MASTER CLASS LIST");
    draw_box_bottom();
    printf("\n");

    if (!list || cnt == 0) {
        center_println("No students found.");
        system("pause");
        return;
    }

    int pad = box_pad();

    /* TABLE HEADER */
    print_padding(pad);
    printf("╔══════╦══════════════════════════════════════════════════════════╗\n");
    print_padding(pad);
    printf("║ No.  ║ Name                                                     ║\n");
    print_padding(pad);
    printf("╠══════╬══════════════════════════════════════════════════════════╣\n");

    int i;
    for (i = 0; i < cnt; i++) {
        print_padding(pad);
       char temp[256];
     strcpy(temp, list[i]);
     normalize_ascii(temp);

     printf("║ %-4d ║ %-56s ║\n", i + 1, temp);

    }

    print_padding(pad);
    printf("╚══════╩══════════════════════════════════════════════════════════╝\n");

    free_classlist(list, cnt);
    center_println("Press any key to return...");
    _getch();
}


/* ---------- Edit Class List (Add / Remove / Edit) ---------- */
void edit_classlist_bscs(void) {
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("EDIT CLASS LIST - BSCS"); draw_box_bottom();
        printf("\n");
        draw_box_top();
        draw_box_item("1) Add Student");
        draw_box_item("2) Remove Student (by No.)");
        draw_box_item("3) Edit Student Name (by No.)");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();
        if (ch == '0') break;
        else if (ch == '1') {
            /* Add Student */
            char newname[FIELD_LEN] = {0};
            FieldDesc fd[1];
            strcpy(fd[0].label, "Full Name (Last, First Middle...)");
            fd[0].buf = newname; fd[0].buflen = sizeof(newname); fd[0].mask = 0;
            if (!edit_fields_in_box("ADD STUDENT", fd, 1)) { clearScreen(); center_println("Cancelled."); system("pause"); continue; }
            trim_whitespace(newname);
            if (!newname[0]) { clearScreen(); center_println("Name required."); system("pause"); continue; }
            int cnt=0; char **list = load_classlist(&cnt);
            char **narr = realloc(list, (cnt+1)*sizeof(char*));
            if (!narr) { free_classlist(list, cnt); clearScreen(); center_println("Memory error."); system("pause"); continue; }
            list = narr;
            list[cnt] = malloc(strlen(newname)+1);
            strcpy(list[cnt], newname);
            cnt++;
            save_classlist(list, cnt);
            free_classlist(list, cnt);
            clearScreen(); center_println("Student added."); system("pause");
        }
        else if (ch == '2') {
            /* Remove Student */
            int cnt=0; char **list = load_classlist(&cnt);
            if (cnt == 0) { clearScreen(); center_println("No students found."); system("pause"); free_classlist(list,cnt); continue; }
            /* show list briefly */
            clearScreen();
            draw_box_top(); draw_box_centered_text("REMOVE STUDENT - Current List"); draw_box_bottom();
            for (int i = 0; i < cnt; ++i) {
                char buf[256];
                snprintf(buf, sizeof(buf), "%2d) %s", i+1, list[i]);
                draw_box_item(buf);
            }
            draw_box_bottom();
            center_println("Enter student No. to remove (0 to cancel): ");
            char inp[16]; int num = 0;
            fgets(inp, sizeof(inp), stdin);
            trim_newline(inp);
            if (!inp[0]) { free_classlist(list,cnt); continue; }
            num = atoi(inp);
            if (num <= 0 || num > cnt) { free_classlist(list,cnt); clearScreen(); center_println("Cancelled or invalid number."); system("pause"); continue; }
            /* remove */
            free(list[num-1]);
            for (int k = num-1; k < cnt-1; ++k) list[k] = list[k+1];
            cnt--;
            list = realloc(list, cnt ? cnt * sizeof(char*) : 0);
            save_classlist(list, cnt);
            free_classlist(list, cnt);
            clearScreen(); center_println("Student removed."); system("pause");
        }
        else if (ch == '3') {
            /* Edit Student Name */
            int cnt=0; char **list = load_classlist(&cnt);
            if (cnt == 0) { clearScreen(); center_println("No students found."); system("pause"); free_classlist(list,cnt); continue; }
            /* show list briefly */
            clearScreen();
            draw_box_top(); draw_box_centered_text("EDIT STUDENT - Current List"); draw_box_bottom();
            for (int i = 0; i < cnt; ++i) {
                char buf[256];
                snprintf(buf, sizeof(buf), "%2d) %s", i+1, list[i]);
                draw_box_item(buf);
            }
            draw_box_bottom();
            center_println("Enter student No. to edit (0 to cancel): ");
            char inp[16]; int num = 0;
            fgets(inp, sizeof(inp), stdin);
            trim_newline(inp);
            if (!inp[0]) { free_classlist(list,cnt); continue; }
            num = atoi(inp);
            if (num <= 0 || num > cnt) { free_classlist(list,cnt); clearScreen(); center_println("Cancelled or invalid number."); system("pause"); continue; }
            char newname[FIELD_LEN]; strcpy(newname, list[num-1]);
            FieldDesc fd[1];
            strcpy(fd[0].label, "New Full Name"); fd[0].buf = newname; fd[0].buflen = sizeof(newname); fd[0].mask = 0;
            if (!edit_fields_in_box("EDIT STUDENT NAME", fd, 1)) { free_classlist(list,cnt); clearScreen(); center_println("Cancelled."); system("pause"); continue; }
            trim_whitespace(newname);
            if (!newname[0]) { free_classlist(list,cnt); clearScreen(); center_println("Name required."); system("pause"); continue; }
            free(list[num-1]);
            list[num-1] = malloc(strlen(newname)+1);
            strcpy(list[num-1], newname);
            save_classlist(list, cnt);
            free_classlist(list, cnt);
            clearScreen(); center_println("Student name updated."); system("pause");
        }
    }
}

/* ---------- Mark Attendance (simple per-student walk) ---------- */
void mark_attendance_bscs(void) {
    int cnt = 0;
    char **list = load_classlist(&cnt);
    if (cnt == 0) {
        clearScreen(); center_println("No students in class list."); system("pause"); free_classlist(list,cnt); return;
    }

    /* statuses array */
    char **status = malloc(cnt * sizeof(char*));
    for (int i = 0; i < cnt; ++i) {
        status[i] = malloc(16);
        strcpy(status[i], "Absent"); /* default */
    }

    /* For each student, prompt for P/A/L or S(skip) */
    for (int i = 0; i < cnt; ++i) {
        while (1) {
            clearScreen();
            draw_box_top(); draw_box_centered_text("MARK ATTENDANCE - BSCS"); draw_box_bottom();
            printf("\n");
            char buf[256];
            snprintf(buf, sizeof(buf), "%d) %s", i+1, list[i]);
            draw_box_top();
            draw_box_item(buf);
            char cur[64]; snprintf(cur, sizeof(cur), "Current status: %s", status[i]); draw_box_item(cur);
            draw_box_item("Press P = Present | A = Absent | L = Late | S = Skip/Keep");
            draw_box_bottom();
            int c = _getch();
            if (c == 'P' || c == 'p') { strcpy(status[i], "Present"); break; }
            else if (c == 'A' || c == 'a') { strcpy(status[i], "Absent"); break; }
            else if (c == 'L' || c == 'l') { strcpy(status[i], "Late"); break; }
            else if (c == 'S' || c == 's') { break; }
            else continue;
        }
    }

    /* Save attendance file with timestamp for each student */
    FILE *f = fopen(ATTENDANCE_BSCS_FILE, "a");
    char ts[64];
    timestamp_now(ts, sizeof(ts));
    if (f) {
        for (int i = 0; i < cnt; ++i) {
            /* format: name|status|timestamp */
            fprintf(f, "%s|%s|%s\n", list[i], status[i], ts);
        }
        fclose(f);
    }

    /* cleanup */
    for (int i = 0; i < cnt; ++i) free(status[i]);
    free(status);
    free_classlist(list, cnt);

    clearScreen(); center_println("Attendance saved to attendance_bscs.csv"); system("pause");
}
/* ============================================================
                B S O A    C L A S S L I S T
   ============================================================ */

/* Create file if missing */
void init_classlist_bsoa_if_missing(void) {
    FILE *f = fopen(CLASSLIST_BSOA_FILE, "r");
    if (f) {
        char buf[16];
        if (fgets(buf, sizeof(buf), f) != NULL) {
            fclose(f);
            return;
        }
        fclose(f);
    }

    FILE *o = fopen(CLASSLIST_BSOA_FILE, "w");
    if (!o) return;

    /* Alphabetical mixed BSOA list */
    fprintf(o, "Canela, Razek Maicca G.\n");
    fprintf(o, "Dacles, Khate A.\n");
    fprintf(o, "Degayo, Princess B.\n");
    fprintf(o, "Durante, Mark Lorenz H.\n");
    fprintf(o, "Familiar, Marc Jeric R.\n");
    fprintf(o, "Fortaleza, Abegail C.\n");
    fprintf(o, "Mero, Nolie Y.\n");
    fprintf(o, "Pacis, Jerald S.\n");
    fprintf(o, "Pulleda, Wina\n");
    fprintf(o, "Rafols, Dianna Rome P.\n");
    fprintf(o, "Remoto, Mary Divine Grace B.\n");
    fprintf(o, "Rodriguez, Roiland G.\n");
    fprintf(o, "Tambungan, Wenlian-Misia D.\n");
    fprintf(o, "Vanzuela, Rhianna Mae O.\n");
    fprintf(o, "Victoria, Marjohn\n");

    fclose(o);
}

/* Load list */
char **load_classlist_bsoa(int *out_count) {
    init_classlist_bsoa_if_missing();
    FILE *f = fopen(CLASSLIST_BSOA_FILE, "r");
    if (!f) { *out_count = 0; return NULL; }

    char line[MAX_LINE];
    char **arr = NULL;
    int cnt = 0, cap = 0;

    while (fgets(line, sizeof(line), f)) {
        trim_newline(line);
        trim_whitespace(line);
        if (!line[0]) continue;

        if (cnt + 1 > cap) {
            cap = cap ? cap * 2 : 8;
            arr = realloc(arr, cap * sizeof(char *));
        }
        arr[cnt] = malloc(strlen(line) + 1);
        strcpy(arr[cnt], line);
        cnt++;
    }

    fclose(f);
    *out_count = cnt;
    return arr;
}

int save_classlist_bsoa(char **arr, int count) {
    FILE *f = fopen(CLASSLIST_BSOA_FILE, "w");
    if (!f) return 0;

    for (int i = 0; i < count; i++)
        fprintf(f, "%s\n", arr[i]);

    fclose(f);
    return 1;
}

/* ============================================================
                    VIEW CLASS LIST - BSOA
   ============================================================ */
void view_classlist_bsoa(void) {
    int cnt = 0;
    char **list = load_classlist_bsoa(&cnt);

    clearScreen();
    draw_box_top(); 
    draw_box_centered_text("BSOA - MASTER CLASS LIST"); 
    draw_box_bottom();
    printf("\n");

    int pad = box_pad();

    print_padding(pad); printf("╔══════╦══════════════════════════════════════════════════════════╗\n");
    print_padding(pad); printf("║ No.  ║ Name                                                     ║\n");
    print_padding(pad); printf("╠══════╬══════════════════════════════════════════════════════════╣\n");

    for (int i = 0; i < cnt; i++) {
        char buf[256];
        snprintf(buf, sizeof(buf), "║ %-4d ║ %-56s ║\n", i + 1, list[i]);
        print_padding(pad); printf("%s", buf);
    }

    print_padding(pad); printf("╚══════╩══════════════════════════════════════════════════════════╝\n");

    free_classlist(list, cnt);
    center_println("Press any key to return...");
    _getch();
}

/* ============================================================
                    EDIT CLASS LIST - BSOA
   ============================================================ */
void edit_classlist_bsoa(void) {
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("EDIT CLASS LIST - BSOA"); draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) Add Student");
        draw_box_item("2) Remove Student");
        draw_box_item("3) Edit Student Name");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();

        if (ch == '0') break;

        /* -------- ADD -------- */
        else if (ch == '1') {
            char newname[FIELD_LEN] = {0};
            FieldDesc fd[1];
            strcpy(fd[0].label, "Full Name");
            fd[0].buf = newname; fd[0].buflen = sizeof(newname); fd[0].mask = 0;

            if (!edit_fields_in_box("ADD STUDENT (BSOA)", fd, 1)) {
                clearScreen(); center_println("Cancelled."); system("pause"); continue;
            }

            trim_whitespace(newname);
            if (!newname[0]) { clearScreen(); center_println("Name required."); system("pause"); continue; }

            int cnt = 0; char **list = load_classlist_bsoa(&cnt);

            list = realloc(list, (cnt + 1) * sizeof(char *));
            list[cnt] = malloc(strlen(newname) + 1);
            strcpy(list[cnt], newname);
            cnt++;

            save_classlist_bsoa(list, cnt);
            free_classlist(list, cnt);

            clearScreen(); center_println("Added."); system("pause");
        }

        /* -------- REMOVE -------- */
        else if (ch == '2') {
            int cnt = 0; char **list = load_classlist_bsoa(&cnt);

            if (cnt == 0) {
                clearScreen(); center_println("No students."); system("pause");
                free_classlist(list, cnt); continue;
            }

            clearScreen();
            draw_box_top(); draw_box_centered_text("REMOVE STUDENT - BSOA"); draw_box_bottom();

            for (int i = 0; i < cnt; i++) {
                char buf[256]; snprintf(buf, sizeof(buf), "%2d) %s", i + 1, list[i]);
                draw_box_item(buf);
            }
            draw_box_bottom();

            center_println("Enter No. (0 cancel):");
            char inp[16]; fgets(inp, sizeof(inp), stdin);
            int num = atoi(inp);

            if (num <= 0 || num > cnt) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Invalid."); system("pause"); continue;
            }

            free(list[num - 1]);
            for (int k = num - 1; k < cnt - 1; k++) list[k] = list[k+1];
            cnt--;

            list = realloc(list, cnt * sizeof(char *));
            save_classlist_bsoa(list, cnt);

            free_classlist(list, cnt);

            clearScreen(); center_println("Removed."); system("pause");
        }

        /* -------- EDIT -------- */
        else if (ch == '3') {
            int cnt = 0; char **list = load_classlist_bsoa(&cnt);

            if (cnt == 0) {
                clearScreen(); center_println("No students."); system("pause");
                free_classlist(list, cnt); continue;
            }

            clearScreen();
            draw_box_top(); draw_box_centered_text("EDIT STUDENT - BSOA"); draw_box_bottom();

            for (int i = 0; i < cnt; i++) {
                char buf[256]; snprintf(buf, sizeof(buf), "%2d) %s", i + 1, list[i]);
                draw_box_item(buf);
            }
            draw_box_bottom();

            center_println("Enter No. (0 cancel):");
            char inp[16]; fgets(inp, sizeof(inp), stdin);
            int num = atoi(inp);

            if (num <= 0 || num > cnt) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Invalid."); system("pause"); continue;
            }

            char newname[FIELD_LEN];
            strcpy(newname, list[num - 1]);

            FieldDesc fd[1];
            strcpy(fd[0].label, "New Name");
            fd[0].buf = newname; fd[0].buflen = sizeof(newname); fd[0].mask = 0;

            if (!edit_fields_in_box("EDIT NAME (BSOA)", fd, 1)) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Cancelled."); system("pause");
                continue;
            }

            trim_whitespace(newname);
            if (!newname[0]) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Name required."); system("pause");
                continue;
            }

            free(list[num - 1]);
            list[num - 1] = malloc(strlen(newname) + 1);
            strcpy(list[num - 1], newname);

            save_classlist_bsoa(list, cnt);
            free_classlist(list, cnt);

            clearScreen(); center_println("Updated."); system("pause");
        }
    }
}

/* ============================================================
                    MARK ATTENDANCE - BSOA
   ============================================================ */
void mark_attendance_bsoa(void) {
    int cnt = 0;
    char **list = load_classlist_bsoa(&cnt);

    if (cnt == 0) {
        clearScreen(); center_println("No students."); system("pause");
        free_classlist(list, cnt);
        return;
    }

    char **status = malloc(cnt * sizeof(char *));
    for (int i = 0; i < cnt; i++) {
        status[i] = malloc(16);
        strcpy(status[i], "Absent");
    }

    for (int i = 0; i < cnt; i++) {
        while (1) {
            clearScreen();
            draw_box_top(); draw_box_centered_text("MARK ATTENDANCE - BSOA"); draw_box_bottom();
            printf("\n");

            char buf[256];
            snprintf(buf, sizeof(buf), "%d) %s", i + 1, list[i]);
            draw_box_top();
            draw_box_item(buf);

            char cur[64];
            snprintf(cur, sizeof(cur), "Current: %s", status[i]);
            draw_box_item(cur);

            draw_box_item("P = Present | A = Absent | L = Late | S = Skip");
            draw_box_bottom();

            int c = _getch();

            if (c == 'P' || c == 'p') { strcpy(status[i], "Present"); break; }
            else if (c == 'A' || c == 'a') { strcpy(status[i], "Absent"); break; }
            else if (c == 'L' || c == 'l') { strcpy(status[i], "Late"); break; }
            else if (c == 'S' || c == 's') break;
        }
    }

    FILE *f = fopen(ATTENDANCE_BSOA_FILE, "a");
    char ts[64];
    timestamp_now(ts, sizeof(ts));

    if (f) {
        for (int i = 0; i < cnt; i++)
            fprintf(f, "%s|%s|%s\n", list[i], status[i], ts);
        fclose(f);
    }

    for (int i = 0; i < cnt; i++) free(status[i]);
    free(status);
    free_classlist(list, cnt);

    clearScreen(); center_println("Attendance saved (BSOA)."); system("pause");
}
/* ============================================================
                B T v T E D   C L A S S L I S T
   ============================================================ */

/* Create file if missing */
void init_classlist_btvted_if_missing(void) {
    FILE *f = fopen(CLASSLIST_BTVTED_FILE, "r");
    if (f) {
        char buf[16];
        if (fgets(buf, sizeof(buf), f) != NULL) {
            fclose(f);
            return;
        }
        fclose(f);
    }

    FILE *o = fopen(CLASSLIST_BTVTED_FILE, "w");
    if (!o) return;

    /* Alphabetical BTvTED list */
    fprintf(o, "Abbang, John Eric\n");
    fprintf(o, "Albao, Mark Lestern");
    fprintf(o, "Amaranto, Joana Marie\n");
    fprintf(o, "Argota, Ryan\n");
    fprintf(o, "Arsolon, Rebecca\n");
    fprintf(o, "Asanza, Clariz\n");
    fprintf(o, "Balucas, Jhanmer\n");
    fprintf(o, "Gabayno, Bernadette\n");
    fprintf(o, "Gabriel, Ayesha\n");
    fprintf(o, "Garilao, Angel\n");
    fprintf(o, "Labasbas, Maycie\n");
    fprintf(o, "Llabres, Gemmar\n");
    fprintf(o, "Marticio, Anna Marie\n");
    fprintf(o, "Matchina, Shaine\n");
    fprintf(o, "Rodriguez, Winniecha\n");
    fprintf(o, "Rotoni, Christian\n");
    fprintf(o, "Samonte, Criz Ghabriel\n");
    fprintf(o, "Velasco, Kurt\n");

    fclose(o);
}

/* Load classlist */
char **load_classlist_btvted(int *out_count) {
    init_classlist_btvted_if_missing();
    FILE *f = fopen(CLASSLIST_BTVTED_FILE, "r");
    if (!f) { *out_count = 0; return NULL; }

    char line[MAX_LINE];
    char **arr = NULL;
    int cnt = 0, cap = 0;

    while (fgets(line, sizeof(line), f)) {
        trim_newline(line);
        trim_whitespace(line);
        if (!line[0]) continue;

        if (cnt + 1 > cap) {
            cap = cap ? cap * 2 : 8;
            arr = realloc(arr, cap * sizeof(char *));
        }
        arr[cnt] = malloc(strlen(line) + 1);
        strcpy(arr[cnt], line);
        cnt++;
    }

    fclose(f);
    *out_count = cnt;
    return arr;
}

int save_classlist_btvted(char **arr, int count) {
    FILE *f = fopen(CLASSLIST_BTVTED_FILE, "w");
    if (!f) return 0;

    for (int i = 0; i < count; i++)
        fprintf(f, "%s\n", arr[i]);

    fclose(f);
    return 1;
}

/* ============================================================
                    VIEW CLASS LIST - BTvTED
   ============================================================ */
void view_classlist_btvted(void) {
    int cnt = 0;
    char **list = load_classlist_btvted(&cnt);

    clearScreen();
    draw_box_top(); 
    draw_box_centered_text("BTvTED - MASTER CLASS LIST"); 
    draw_box_bottom();
    printf("\n");

    int pad = box_pad();

    print_padding(pad); printf("╔══════╦══════════════════════════════════════════════════════════╗\n");
    print_padding(pad); printf("║ No.  ║ Name                                                     ║\n");
    print_padding(pad); printf("╠══════╬══════════════════════════════════════════════════════════╣\n");

    for (int i = 0; i < cnt; i++) {
        char buf[256];
        snprintf(buf, sizeof(buf), "║ %-4d ║ %-56s ║\n", i + 1, list[i]);
        print_padding(pad); printf("%s", buf);
    }

    print_padding(pad); printf("╚══════╩══════════════════════════════════════════════════════════╝\n");

    free_classlist(list, cnt);
    center_println("Press any key to return...");
    _getch();
}

/* ============================================================
                    EDIT CLASS LIST - BTvTED
   ============================================================ */
void edit_classlist_btvted(void) {
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("EDIT CLASS LIST - BTvTED"); draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) Add Student");
        draw_box_item("2) Remove Student");
        draw_box_item("3) Edit Student Name");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();

        if (ch == '0') break;

        /* -------- ADD -------- */
        else if (ch == '1') {
            char newname[FIELD_LEN] = {0};
            FieldDesc fd[1];
            strcpy(fd[0].label, "Full Name");
            fd[0].buf = newname; fd[0].buflen = sizeof(newname); fd[0].mask = 0;

            if (!edit_fields_in_box("ADD STUDENT (BTvTED)", fd, 1)) {
                clearScreen(); center_println("Cancelled."); system("pause"); continue;
            }

            trim_whitespace(newname);
            if (!newname[0]) { clearScreen(); center_println("Name required."); system("pause"); continue; }

            int cnt = 0; char **list = load_classlist_btvted(&cnt);

            list = realloc(list, (cnt + 1) * sizeof(char *));
            list[cnt] = malloc(strlen(newname) + 1);
            strcpy(list[cnt], newname);
            cnt++;

            save_classlist_btvted(list, cnt);
            free_classlist(list, cnt);

            clearScreen(); center_println("Added."); system("pause");
        }

        /* -------- REMOVE -------- */
        else if (ch == '2') {
            int cnt = 0; char **list = load_classlist_btvted(&cnt);

            if (cnt == 0) {
                clearScreen(); center_println("No students."); system("pause");
                free_classlist(list, cnt); continue;
            }

            clearScreen();
            draw_box_top(); draw_box_centered_text("REMOVE STUDENT - BTvTED"); draw_box_bottom();

            for (int i = 0; i < cnt; i++) {
                char buf[256]; snprintf(buf, sizeof(buf), "%2d) %s", i + 1, list[i]);
                draw_box_item(buf);
            }
            draw_box_bottom();

            center_println("Enter No. (0 cancel):");
            char inp[16]; fgets(inp, sizeof(inp), stdin);
            int num = atoi(inp);

            if (num <= 0 || num > cnt) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Invalid."); system("pause"); continue;
            }

            free(list[num - 1]);
            for (int k = num - 1; k < cnt - 1; k++) list[k] = list[k+1];
            cnt--;

            list = realloc(list, cnt * sizeof(char *));
            save_classlist_btvted(list, cnt);

            free_classlist(list, cnt);

            clearScreen(); center_println("Removed."); system("pause");
        }

        /* -------- EDIT -------- */
        else if (ch == '3') {
            int cnt = 0; char **list = load_classlist_btvted(&cnt);

            if (cnt == 0) {
                clearScreen(); center_println("No students."); system("pause");
                free_classlist(list, cnt); continue;
            }

            clearScreen();
            draw_box_top(); draw_box_centered_text("EDIT STUDENT - BTvTED"); draw_box_bottom();

            for (int i = 0; i < cnt; i++) {
                char buf[256]; snprintf(buf, sizeof(buf), "%2d) %s", i + 1, list[i]);
                draw_box_item(buf);
            }
            draw_box_bottom();

            center_println("Enter No. (0 cancel):");
            char inp[16]; fgets(inp, sizeof(inp), stdin);
            int num = atoi(inp);

            if (num <= 0 || num > cnt) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Invalid."); system("pause"); continue;
            }

            char newname[FIELD_LEN];
            strcpy(newname, list[num - 1]);

            FieldDesc fd[1];
            strcpy(fd[0].label, "New Name");
            fd[0].buf = newname; fd[0].buflen = sizeof(newname); fd[0].mask = 0;

            if (!edit_fields_in_box("EDIT NAME (BTvTED)", fd, 1)) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Cancelled."); system("pause");
                continue;
            }

            trim_whitespace(newname);
            if (!newname[0]) {
                free_classlist(list, cnt);
                clearScreen(); center_println("Name required."); system("pause");
                continue;
            }

            free(list[num - 1]);
            list[num - 1] = malloc(strlen(newname) + 1);
            strcpy(list[num - 1], newname);

            save_classlist_btvted(list, cnt);
            free_classlist(list, cnt);

            clearScreen(); center_println("Updated."); system("pause");
        }
    }
}

/* ============================================================
                    MARK ATTENDANCE - BTvTED
   ============================================================ */
void mark_attendance_btvted(void) {
    int cnt = 0;
    char **list = load_classlist_btvted(&cnt);

    if (cnt == 0) {
        clearScreen(); center_println("No students."); system("pause");
        free_classlist(list, cnt);
        return;
    }

    char **status = malloc(cnt * sizeof(char *));
    for (int i = 0; i < cnt; i++) {
        status[i] = malloc(16);
        strcpy(status[i], "Absent");
    }

    for (int i = 0; i < cnt; i++) {
        while (1) {
            clearScreen();
            draw_box_top(); draw_box_centered_text("MARK ATTENDANCE - BTvTED"); draw_box_bottom();
            printf("\n");

            char buf[256];
            snprintf(buf, sizeof(buf), "%d) %s", i + 1, list[i]);
            draw_box_top();
            draw_box_item(buf);

            char cur[64];
            snprintf(cur, sizeof(cur), "Current: %s", status[i]);
            draw_box_item(cur);

            draw_box_item("P = Present | A = Absent | L = Late | S = Skip");
            draw_box_bottom();

            int c = _getch();

            if (c == 'P' || c == 'p') { strcpy(status[i], "Present"); break; }
            else if (c == 'A' || c == 'a') { strcpy(status[i], "Absent"); break; }
            else if (c == 'L' || c == 'l') { strcpy(status[i], "Late"); break; }
            else if (c == 'S' || c == 's') break;
        }
    }

    FILE *f = fopen(ATTENDANCE_BTVTED_FILE, "a");
    char ts[64];
    timestamp_now(ts, sizeof(ts));

    if (f) {
        for (int i = 0; i < cnt; i++)
            fprintf(f, "%s|%s|%s\n", list[i], status[i], ts);
        fclose(f);
    }

    for (int i = 0; i < cnt; i++) free(status[i]);
    free(status);
    free_classlist(list, cnt);

    clearScreen(); center_println("Attendance saved (BTvTED)."); system("pause");
}

/* ---------------------- TEACHER ATTENDANCE HELPERS (ADDED) ---------------------- */

/* Teacher Attendance Menu (Time In / Time Out / View / Mark student attendance) */
void teacher_attendance_menu(const char *username, const char *program) {
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("TEACHER ATTENDANCE"); draw_box_bottom();
        printf("\n");
        draw_box_top();
        draw_box_item("1) Time In");
        draw_box_item("2) Time Out");
        draw_box_item("3) View My Attendance Logs");
        draw_box_item("4) Mark Student Attendance (BSCS/BSOA/BTvTED)");
        draw_box_item("0) Back");
        draw_box_bottom();
	
        int ch = _getch();
        if (ch == '0') break;
        else if (ch == '1') {
            if (record_attendance_c("teacher", username, "TIME-IN")) {
                clearScreen(); center_println("Time In recorded."); system("pause");
            } else {
                clearScreen(); center_println("Failed to record Time In."); system("pause");
            }
        }
        else if (ch == '2') {
            if (record_attendance_c("teacher", username, "TIME-OUT")) {
                clearScreen(); center_println("Time Out recorded."); system("pause");
            } else {
                clearScreen(); center_println("Failed to record Time Out."); system("pause");
            }
        }
        else if (ch == '3') {
            teacher_view_my_attendance(username, program);

        }
        else if (ch == '4') {
            teacher_mark_student_attendance();
        }
    }
}
void registrar_input_teacher_attendance(void) {
    char teacher[FIELD_LEN] = {0};
    FieldDesc fd[1];

    strcpy(fd[0].label, "Teacher Username");
    fd[0].buf = teacher;
    fd[0].buflen = sizeof(teacher);
    fd[0].mask = 0;

    if (!edit_fields_in_box("INPUT TEACHER ATTENDANCE", fd, 1))
        return;

    trim_whitespace(teacher);
    if (!teacher[0]) return;

    clearScreen();
    draw_box_top();
    draw_box_centered_text("SELECT STATUS");
    draw_box_bottom();
    printf("\n");

    draw_box_top();
    draw_box_item("1) Present");
    draw_box_item("2) Late");
    draw_box_item("3) Absent");
    draw_box_bottom();

    int ch = _getch();
    if (ch == '1') record_attendance_c("teacher", teacher, "Present");
    else if (ch == '2') record_attendance_c("teacher", teacher, "Late");
    else if (ch == '3') record_attendance_c("teacher", teacher, "Absent");

    clearScreen();
    center_println("Teacher attendance recorded.");
    system("pause");
}

/* ---------------------- REGISTRAR ATTENDANCE ---------------------- */
void registrar_attendance_menu(const char *username) {
    while (1) {
        clearScreen();
        draw_box_top();
        draw_box_centered_text("REGISTRAR ATTENDANCE");
        draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) Time In");
        draw_box_item("2) Time Out");
        draw_box_item("3) View My Attendance");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();
        if (ch == '0') break;
        else if (ch == '1') record_attendance_c("registrar", username, "TIME-IN");
        else if (ch == '2') record_attendance_c("registrar", username, "TIME-OUT");
      else if (ch == '3') {
    registrar_view_my_attendance(username);
}
    }
}



/* View teacher's own attendance from attendance_teacher.csv (format: username,timestamp,note) */
 void registrar_view_class_attendance(void) {
    while (1) {
        clearScreen();
        draw_box_top();
        draw_box_centered_text("CLASS ATTENDANCE RECORDS");
        draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) BSCS Attendance");
        draw_box_item("2) BSOA Attendance");
        draw_box_item("3) BTVTED Attendance");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();
        if (ch == '0') break;

        if (ch == '1')
            display_class_attendance_box(
    "BSCS",
    "CS101",
    "Computer Programming",
    "Instructor Name",
    "BSCS - 1st Year",
    "BSCS-1M1",
    "2025-12-14",
    ATTENDANCE_BSCS_FILE
);

           
        else if (ch == '2')
            display_class_attendance_box(
    "BSOA",
    "OA101",
    "Office Administration",
    "Instructor Name",
    "BSOA - 1st Year",
    "BSOA-1M1",
    "2025-12-14",
    ATTENDANCE_BSOA_FILE
);

           
        else if (ch == '3')
            display_class_attendance_box(
    "BTVTED",
    "TV101",
    "Technical Vocational Education",
    "Instructor Name",
    "BTVTED - 1st Year",
    "BTVTED-1M1",
    "2025-12-14",
    ATTENDANCE_BTVTED_FILE
);

         
    }
}



/* Let teacher choose which student attendance to mark (calls existing mark_attendance_* functions) */
void teacher_mark_student_attendance(void) {
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("MARK STUDENT ATTENDANCE"); draw_box_bottom();
        printf("\n");
        draw_box_top();
        draw_box_item("1) BSCS");
        draw_box_item("2) BSOA");
        draw_box_item("3) BTvTED");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();
        if (ch == '0') break;
        else if (ch == '1') {
            mark_attendance_bscs();
        }
        else if (ch == '2') {
            mark_attendance_bsoa();
        }
        else if (ch == '3') {
            mark_attendance_btvted();
        }
    }
}


/* ---------- Schedule printing (BSCS, BSOA, BTVTED) ---------- */
/* For brevity the same schedule functions (show_bscs_schedule, show_bsoa_schedule, show_btvted_schedule, show_weekly_schedule)
   are kept unchanged from your file content. Insert them here or keep the existing ones. */

/* --- BSCS schedule --- */
void show_bscs_schedule(void) {
    system("mode con: cols=150 lines=90");
	printf("╔════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                         BSCS-1M1 WEEKLY SCHEDULE                                                           ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║    TIME     │        MON         │        TUE         │        WED         │        THU         │        FRI          │        FRI         ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 07:00–08:00 │                    │                    │                    │                    │                     │                    ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:00–08:45 │                    │                    │                    │                    │                     │                    ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:45–09:00 │                                            B R E A K   T I M E                                                               ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 09:00–10:00 │                    │                    │                    │                     │                    │                    ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:00–10:45 │                    │                    │                    │                     │                    │                    ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:45–11:15 │                                            L U N C H   B R E A K                                                             ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 11:15–12:00 │ CC111 LEC 406 MAIN │                    │                    │                     │ CC112 LEC 405 MAIN │   GE111 406 MAIN   ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 12:00–01:00 │ CC112 LEC 405 MAIN │                    │                    │                     │ CC111 LEC 406 MAIN │   GE111 406 MAIN   ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 01:00–02:00 │ CC112 LEC 405 MAIN │                    │                    │                     │ CC111 LEC 406 MAIN │   GE111 406 MAIN   ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:00–02:45 │ CC112 LEC 405 MAIN │   GE112 405 MAIN   │                    │    GE113 405 MAIN   │                    │   NSTP1 406 MAIN   ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:45–03:00 │                                            B R E A K   T I M E                                                               ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 03:00–04:00 │   GE113 105 ANNEX  │   GE112 405 MAIN   │                    │                     │ CC111 LAB 406 MAIN │   NSTP1 406 MAIN   ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:00–04:45 │   PLS 105 ANNEX    │   GE112 405 MAIN   │                    │                     │ CC111 LAB 406 MAIN │   NSTP1 406 MAIN   ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:45–05:15 │                                            B R E A K   T I M E                                                               ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 05:15–06:00 │  GE113 105 ANNEX   │ PATHFIT 1 405 MAIN │                    │                     │ CC111 LAB 406 MAIN │                    ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 06:00–07:00 │  GE113 105 ANNEX   │ PATHFIT 1 405 MAIN │                    │                     │                    │                    ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n");

    center_println("Press any key to return...");
    _getch();
}

/* --- BSOA schedule --- */
void show_bsoa_schedule(void) {
    system("mode con: cols=150 lines=90");
    printf("╔═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                        BSOA-1M1 WEEKLY SCHEDULE                                                               ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║    TIME     │        MON        │         TUE          │        WED        │         THU        │          FRI         │          SAT         ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 07:00–08:00 │                   │                      │                   │                    │                      │ OACC102 LEC 411 MAIN ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:00–08:45 │                   │                      │                   │                    │                      │    NSTP1 404 MAIN    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:45–09:00 │                                             B R E A K   T I M E                                                                 ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n"); 
    printf("║ 09:00–10:00 │                   │                      │                   │                    │ OACC102 LEC 411 MAIN │    NSTP1 404 MAIN    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:00–10:45 │                   │                      │                   │                    │                      │    NSTP1 404 MAIN    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:45–11:15 │                                            L U N C H   B R E A K                                                                ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 11:15–12:00 │                   │    GE104 403 MAIN    │                   │                    │                      │                      ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 12:00–01:00 │                   │                      │                   │                    │                      │                      ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 01:00–02:00 │  GE104 104 ANNEX  │ OACC1O2 LEC 411 MAIN │                   │    GE2 408 MAIN    │                      │                      ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:00–02:45 │  GE104 104 ANNEX  │ OACC102 LEC 411 MAIN │                   │    GE2 408 MAI     │                      │    GE101 404 MAIN    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:45–03:00 │                                             B R E A K   T I M E                                                                 ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 03:00–04:00 │                   │ OACC102 LAB CL2 MAIN │                   │    GE2 408 MAIN    │                      │    GE101 404 MAIN    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:00–04:45 │ OACC101 102 ANNEX │ OACC102 LAB CL2 MAIN │                   │ PATHFIT 1 408 MAIN │                      │    GE101 404 MAIN    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:45–05:15 │                                             B R E A K   T I M E                                                                 ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 05:15–06:00 │ OACC101 102 ANNEX │ OACC102 LAB CL2 MAIN │                   │ PATHFIT 1 408 MAIN │                      │                      ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 06:00–07:00 │ OACC101 102 ANNEX │ OACC102 LAB CL2 MAIN │                   │    PLS 408 MAIN    │                      │                      ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n");

    center_println("Press any key to return...");
    _getch();
}

/* --- BTVED schedule --- (kept earlier) */
void show_btvted_schedule(void) {
    system("mode con: cols=150 lines=90");

    printf("╔═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                         BTVTED-1M1 WEEKLY SCHEDULE                                                              ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║    TIME     │         MON         │         TUE         │         WED         │         THU         │         FRI         │         SAT         ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 07:00–08:00 │                     │                     │                     │                     │                     │ TLE101 LEC 403 MAIN ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:00–08:45 │ TLE101 LAB CL2 MAIN │                     │                     │                     │                     │   FCC101 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:45–09:00 │                                               B R E A K   T I M E                                                                 ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 09:00–10:00 │ TLE101 LAB CL2 MAIN │                     │                     │                     │                     │   FCC101 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:00–10:45 │ TLE101 LAB CL2 MAIN │                     │ TLE101 LEC 403 MAIN │ TLE101 LEC 403 MAIN │ TLE101 LEC 403 MAIN │   FCC101 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:45–11:15 │                                              L U N C H   B R E A K                                                                ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 11:15–12:00 │                     │                     │   GE102 104 ANNEX   │                     │                     │    NSTP1 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 12:00–01:00 │   TLE02 402 MAIN    │   GE101 403 MAIN    │   GE102 104 ANNEX   │                     │                     │    NSTP1 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 01:00–02:00 │   TLE02 402 MAIN    │   GE101 403 MAIN    │   GE102 104 ANNEX   │                     │                     │    NSTP1 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:00–02:45 │   TLE02 402 MAIN    │   GE101 403 MAIN    │ PATHFIT1 104 ANNEX  │                     │                     │   FCC102 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:45–03:00 │                                                B R E A K   T I M E                                                                ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 03:00–04:00 │    PLS 102 ANNEX    │ TLE101 LEC 403 MAIN │ PATHFIT1 104 ANNEX  │                     │                     │   FCC102 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:00–04:45 │                     │ TLE101 LEC 403 MAIN │   GE103 104 ANNEX   │                     │                     │   FCC102 403 MAIN   ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:45–05:15 │                                                B R E A K   T I M E                                                                ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 05:15–06:00 │                     │                     │   GE103 104 ANNEX   │                     │                     │                     ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 06:00–07:00 │                     │                     │   GE103 104 ANNEX   │                     │                     │                     ║\n");
    printf("╚═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n");

    center_println("Press any key to return...");
    _getch();
}

void show_weekly_schedule(const char *program) {
    char norm[FIELD_LEN];
    size_t i;
    for (i = 0; i < sizeof(norm)-1 && program && program[i]; ++i)
        norm[i] = (char)toupper((unsigned char)program[i]);
    norm[i] = 0;

    if (strstr(norm, "BSCS")) show_bscs_schedule();
    else if (strstr(norm, "BSOA")) show_bsoa_schedule();
    else if (strstr(norm, "BTVTED")) show_btvted_schedule();  // <-- ⭐ ADD THIS
    else {
        draw_box_top();
        draw_box_centered_text("SCHEDULE");
        draw_box_centered_text("No schedule available for your program.");
        draw_box_bottom();
        center_println("Press any key to return...");
        _getch();
    }
}
void mission_vision_screen() {
    clearScreen();

    /* ============================================================ */
    /*                         PAGE TITLE                           */
    /* ============================================================ */
    printf("╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║              PHILTECH GMA - HISTORY, MISSION & VISION             ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");

    /* ============================================================ */
    /*                           HISTORY                             */
    /* ============================================================ */
    printf("╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                         PHILTECH GMA - HISTORY                    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║ Philtech GMA began in 2010 as a technical school founded by       ║\n");
    printf("║ professionals offering technology-focused programs.               ║\n");
    printf("║                                                                   ║\n");
    printf("║ It expanded with TESDA registration in 2013 and DepEd approval    ║\n");
    printf("║in 2016, allowing SHS and technical-vocational programs.           ║\n");
    printf("║                                                                   ║\n");
    printf("║ Now celebrating its 15th year (August 2025), Philtech continues   ║\n");
    printf("║ to uphold academic excellence and develop globally competitive    ║\n");
    printf("║ graduates at its Cavite campus.                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n\n");

    /* ============================================================ */
    /*                        KEY MILESTONES                         */
    /* ============================================================ */
    printf("╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                           KEY MILESTONES                          ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║ • 2010: Founded by 11 professionals (engineers, IT experts,       ║\n");
    printf("║         and educators).                                           ║\n");
    printf("║ • 2013: TESDA registration granted.                               ║\n");
    printf("║ • 2016: DepEd SHS registration approved.                          ║\n");
    printf("║ • 2013–2014: Started 2-year IT, HRS, and BPO programs.            ║\n");
    printf("║ • Branches: Tanay (Rizal), Sta. Rosa (Laguna), and GMA (Cavite    ║\n");
    printf("║ • Vision: \"Global Success through Academic Excellence\".         ║\n");
    printf("║ • 2025: 15th Anniversary Celebration – August 21, 2025.           ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n\n");

    /* ============================================================ */
    /*                           VISION                              */
    /* ============================================================ */
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║                           PHILTECH VISION                          ║\n");
    printf("╠════════════════════════════════════════════════════════════════════╣\n");
    printf("║ PHILTECH aims to be a leading technical institution that offers    ║\n");
    printf("║ academic excellence and appropriate technology, creating           ║\n");
    printf("║ graduates who are globally competitive and ready to become         ║\n");
    printf("║ pillars in a rapidly changing world.                               ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n");

    /* ============================================================ */
    /*                           MISSION                             */
    /* ============================================================ */
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║                            PHILTECH MISSION                        ║\n");
    printf("╠════════════════════════════════════════════════════════════════════╣\n");
    printf("║ PHILTECH is committed to providing quality education for every     ║\n");
    printf("║ Filipino learner. The institution seeks to develop students who    ║\n");
    printf("║ are values-oriented and prepared academically, socially,           ║\n");
    printf("║ physically, and spiritually for lifelong learning and service to   ║\n");
    printf("║ the nation.                                                        ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n");

    printf("Press any key to return...");
    getch();
}

/* ---------- Enrollment requirements (boxed) ---------- */
void show_enrollment_requirements(void) {
    clearScreen();
    int pad = box_pad();
    print_padding(pad); printf("╔═════════════════════════════════════════════════════════════════════╗\n");
    print_padding(pad); printf("║                  ENROLLMENT REQUIREMENTS (ORIGINAL)                 ║\n");
    print_padding(pad); printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    print_padding(pad); printf("║ • PSA (Original)                                                    ║\n");
    print_padding(pad); printf("║ • SHS Diploma                                                       ║\n");
    print_padding(pad); printf("║ • Certificate of Graduation (SHS)                                   ║\n");
    print_padding(pad); printf("║ • Grade 12 Report Card (Original)                                   ║\n");
    print_padding(pad); printf("║ • Good Moral (Original)                                             ║\n");
    print_padding(pad); printf("║ • SHS Form 137 (Original)                                           ║\n");
    print_padding(pad); printf("║ • 4 pcs 1x1 Picture                                                 ║\n");
    print_padding(pad); printf("║ • 4 pcs Passport Size Picture                                       ║\n");
    print_padding(pad); printf("║ • 1 pc Brown Envelope                                               ║\n");
    print_padding(pad); printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
    print_padding(pad); printf("╔═════════════════════════════════════════════════════════════════════╗\n");
    print_padding(pad); printf("║                            DEAR ENROLLEE                            ║\n");
    print_padding(pad); printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    print_padding(pad); printf("║                                                                     ║\n");
    print_padding(pad); printf("║    Dear Student,                                                    ║\n");
    print_padding(pad); printf("║                                                                     ║\n");
    print_padding(pad); printf("║    Good day!                                                        ║\n");
    print_padding(pad); printf("║                                                                     ║\n");
    print_padding(pad); printf("║         Congratulations on successfully completing your online      ║\n");
    print_padding(pad); printf("║    enrollment at PHILTECH – GMA Campus.Kindly submit the above      ║\n");
    print_padding(pad); printf("║   requirements to the Registrar’s Office on or before the assigned  ║\n");
    print_padding(pad); printf("║ deadline to avoid any delay in the confirmation of your enrollment. ║\n");
    print_padding(pad); printf("║                                                                     ║\n");
    print_padding(pad); printf("║         Thank you for choosing PHILTECH GMA. We look forward to     ║\n");
    print_padding(pad); printf("║    welcoming you as part of our academic community.                 ║\n");
    print_padding(pad); printf("║                                                                     ║\n");
	print_padding(pad); printf("║         Should you have any questions or concerns, please do not    ║\n");
    print_padding(pad); printf("║    hesitate to visit or contact the Registrar’s Office.             ║\n");
    print_padding(pad); printf("║                                                                     ║\n");
    print_padding(pad); printf("║    Sincerely,                                                       ║\n");
    print_padding(pad); printf("║                                                                     ║\n");
    print_padding(pad); printf("║    Registrar                                                        ║\n");
    print_padding(pad); printf("║    PHILTECH – GMA Campus                                            ║\n");
    print_padding(pad); printf("║                                                                     ║\n");
    print_padding(pad); printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
    
    center_println("Press any key to return...");
    _getch();
}

/* ---------- Online Enrollment: Full ---------- */
void online_enrollment_full(const char *username) {
    clearScreen();
    draw_box_top(); draw_box_centered_text("ONLINE ENROLLMENT - FULL FORM"); draw_box_bottom();

    FieldDesc fd[9];
    char address[FIELD_LEN] = {0}, guardian[FIELD_LEN] = {0}, contact[64] = {0};
    char shs_school[FIELD_LEN] = {0}, shs_track[FIELD_LEN] = {0}, program[64] = {0};
    char psa[8] = {0}, form137[8] = {0}, gmoral[8] = {0};

    strcpy(fd[0].label, "Address"); fd[0].buf = address; fd[0].buflen = sizeof(address); fd[0].mask = 0;
    strcpy(fd[1].label, "Guardian Name"); fd[1].buf = guardian; fd[1].buflen = sizeof(guardian); fd[1].mask = 0;
    strcpy(fd[2].label, "Contact Number"); fd[2].buf = contact; fd[2].buflen = sizeof(contact); fd[2].mask = 0;
    strcpy(fd[3].label, "SHS School Graduated"); fd[3].buf = shs_school; fd[3].buflen = sizeof(shs_school); fd[3].mask = 0;
    strcpy(fd[4].label, "SHS Track"); fd[4].buf = shs_track; fd[4].buflen = sizeof(shs_track); fd[4].mask = 0;
    strcpy(fd[5].label, "Program Applying For"); fd[5].buf = program; fd[5].buflen = sizeof(program); fd[5].mask = 0;
    strcpy(fd[6].label, "PSA Submitted? (Y/N)"); fd[6].buf = psa; fd[6].buflen = sizeof(psa); fd[6].mask = 0;
    strcpy(fd[7].label, "Form137 Submitted? (Y/N)"); fd[7].buf = form137; fd[7].buflen = sizeof(form137); fd[7].mask = 0;
    strcpy(fd[8].label, "Good Moral Submitted? (Y/N)"); fd[8].buf = gmoral; fd[8].buflen = sizeof(gmoral); fd[8].mask = 0;

    if (!edit_fields_in_box("FULL ONLINE ENROLLMENT", fd, 9)) {
        clearScreen(); center_println("Cancelled."); system("pause"); return;
    }

    /* trim fields */
    trim_whitespace(address); trim_whitespace(guardian); trim_whitespace(contact);
    trim_whitespace(shs_school); trim_whitespace(shs_track); trim_whitespace(program);
    trim_whitespace(psa); trim_whitespace(form137); trim_whitespace(gmoral);

    FILE *f = fopen("online_enrollment_full.csv", "a");
    if (f) {
        char ts[64]; timestamp_now(ts, sizeof(ts));
        fprintf(f, "%s,%s,%s,%s,%s,%s,%s,%s,%s,%s\n",
            username ? username : "unknown", ts, address, guardian, contact, shs_school, shs_track, program, psa, form137);
        fclose(f);
    }
    clearScreen(); center_println("Full online enrollment submitted (saved to online_enrollment_full.csv)."); system("pause");
}

/* ---------- Student / Teacher / Registrar / Admin menus ---------- */

/* ---------- Registrar: Display Class Attendance Box ---------- */
void display_class_attendance_box(
    const char *program,
    const char *subject_code,
    const char *subject_name,
    const char *instructor,
    const char *course_year,
    const char *section,
    const char *date,
    const char *filename
)
{
    FILE *fp;
    char line[256];
    int no = 1;

    clearScreen();

    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║            REGISTRAR CLASS ATTENDANCE RECORD                 ║\n");
    printf("╠══════════════════════════════════════════════════════════════╣\n");
    printf("║  Program      : %-44s ║\n", program);
    printf("║  Subject Code : %-44s ║\n", subject_code);
    printf("║  Subject Name : %-44s ║\n", subject_name);
    printf("║  Instructor   : %-44s ║\n", instructor);
    printf("║  Course & Yr  : %-44s ║\n", course_year);
    printf("║  Section      : %-44s ║\n", section);
    printf("║  Date         : %-44s ║\n", date);

    printf("╠══════╦══════════════════════╦══════════════╦════════════════╣\n");
    printf("║ No.  ║ Student Name         ║ Status       ║ Remarks        ║\n");
    printf("╠══════╬══════════════════════╬══════════════╬════════════════╣\n");

    fp = fopen(filename, "r");
    if (fp) {
        while (fgets(line, sizeof(line), fp) && no <= 5) {
            char name[64] = "", status[32] = "", remarks[32] = "";
            sscanf(line, "%63[^,],%31[^,],%31[^\n]", name, status, remarks);

            printf("║ %-4d ║ %-20s ║ %-12s ║ %-14s ║\n",
                   no, name, status, remarks);
            no++;
        }
        fclose(fp);
    }

    while (no <= 5) {
        printf("║ %-4s ║ %-20s ║ %-12s ║ %-14s ║\n",
               "", "", "", "");
        no++;
    }

    printf("╚══════╩══════════════════════╩══════════════╩════════════════╝\n");

    system("pause");
}


/* ---------- Teacher: View My Attendance ---------- */
void teacher_view_my_attendance(const char *username, const char *program) {
    FILE *fp;
    char line[MAX_LINE];
    int no = 1;

    clearScreen();

    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                 TEACHER ATTENDANCE RECORD                    ║\n");
    printf("╠══════════════════════════════════════════════════════════════╣\n");
    printf("║  Teacher : %-47s║\n", username ? username : "Unknown");
    printf("║  Program : %-47s║\n", program ? program : "N/A");
    printf("╠══════╦══════════════════════╦══════════════╦════════════════╣\n");
    printf("║ No.  ║ Date                 ║ Time In      ║ Time Out       ║\n");
    printf("╠══════╬══════════════════════╬══════════════╬════════════════╣\n");

    fp = fopen("attendance_teacher.csv", "r");
    if (fp) {
        while (fgets(line, sizeof(line), fp) && no <= 5) {
            char user[64], date[32], tin[16], tout[16];
            if (sscanf(line, "%63[^,],%31[^,],%15[^,],%15[^\n]",
                       user, date, tin, tout) == 4) {
                if (strcmp(user, username) == 0) {
                    printf("║ %-4d ║ %-20s ║ %-12s ║ %-14s ║\n",
                           no++, date, tin, tout);
                }
            }
        }
        fclose(fp);
    }

    while (no <= 5) {
    printf("║      ║                      ║              ║                ║\n");
        no++;
    }

    printf("╚══════╩══════════════════════╩══════════════╩════════════════╝\n");
    system("pause");
}

/* ---------------------- TEACHER MENU (CLEAN REPLACEMENT) ---------------------- */
void teacher_menu_c(const char *username, const char *program) {
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("TEACHER MENU"); draw_box_bottom();
        printf("\n");
        draw_box_top();
        draw_box_item("1) Profile");
        draw_box_item("2) Attendance");
        draw_box_item("3) Class List");
        draw_box_item("4) Schedule");
        draw_box_item("0) Sign Out");
        draw_box_bottom();

        int ch = _getch();
        if (ch == '0') { sign_out_c(); break; }
        else if (ch == '1') { student_profile_menu_c(username, program); }
        else if (ch == '2') { teacher_attendance_menu(username, program); }
        else if (ch == '3') {
            clearScreen();
            draw_box_top(); draw_box_centered_text("CHOOSE CLASS LIST"); draw_box_bottom();
            draw_box_top();
            draw_box_item("1) BSCS");
            draw_box_item("2) BSOA");
            draw_box_item("3) BTvTED");
            draw_box_item("0) Back");
            draw_box_bottom();
            int c = _getch();
            if (c == '1') view_classlist_bscs();
            else if (c == '2') view_classlist_bsoa();
            else if (c == '3') view_classlist_btvted();
        }
        else if (ch == '4') {
            show_weekly_schedule(program);
        }
    }
}

void registrar_menu_c(const char *username) {
    while (1) {
        clearScreen();
        draw_box_top();
        draw_box_centered_text("REGISTRAR MENU");
        draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) Time In / Time Out");
        draw_box_item("2) Class Attendance Records");
        draw_box_item("3) Input Teacher Attendance");
        draw_box_item("4) Student Records");
        draw_box_item("0) Logout");
        draw_box_bottom();

        int ch = _getch();
        if (ch == '0') break;
        else if (ch == '1') registrar_attendance_menu(username);
        else if (ch == '2') registrar_view_class_attendance();
        else if (ch == '3') registrar_input_teacher_attendance();
        else if (ch == '4') registrar_student_records_menu();
    }
}


/* ======================= STUDENT PROFILE MENU (ADDED) ======================= */
void student_profile_menu_c(const char *username, const char *program) {
    while (1) {
        clearScreen();
        draw_box_top(); draw_box_centered_text("PROFILE"); draw_box_bottom();
        printf("\n");
        draw_box_top();
        char line[200];
        snprintf(line, sizeof(line), "Username: %s", username);
        draw_box_item(line);
        snprintf(line, sizeof(line), "Program: %s", program);
        draw_box_item(line);
        draw_box_item("1) Edit Profile");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();
        if (ch=='0') break;
        else if (ch=='1') {
            edit_profile_c(username);
        }
    }
}

void registrar_menu(const char *username) {
    while (1) {
        clearScreen(); draw_box_top(); draw_box_centered_text("REGISTRAR MENU"); draw_box_bottom();
        printf("\n");
        draw_box_top();
        draw_box_item("1) View Private Requests");
        draw_box_item("2) Update Student Records");
        draw_box_item("0) Back");
        draw_box_bottom();
        int ch = _getch();
        if (ch == '0') break;
        clearScreen(); center_println("This option is currently for demo only."); system("pause");
    }
}

void view_profile_c(const char *username)
{
    int cnt = 0;
    Account *arr = load_accounts(&cnt);
    if (!arr) return;

    Account *me = NULL;
    for (int i = 0; i < cnt; i++) {
        if (strcmp(arr[i].username, username) == 0) {
            me = &arr[i];
            break;
        }
    }

    if (!me) {
        clearScreen();
        center_println("Account not found.");
        system("pause");
        free(arr);
        return;
    }

    clearScreen();
    int pad = box_pad();

    /* BUILD FULL NAME */
    char fullname[FIELD_LEN];
    snprintf(fullname, sizeof(fullname), "%s %s",
             me->firstname, me->lastname);

    /* TITLE */
    print_padding(pad);
    printf("╔════════════════════════════════════════════════════════════╗\n");
    print_padding(pad);
    printf("║                    STUDENT PROFILE                         ║\n");
    print_padding(pad);
    printf("╚════════════════════════════════════════════════════════════╝\n\n");

    /* PROFILE BOX */
    print_padding(pad);
    printf("╔════════════════════════════════════════════════════════════╗\n");

    print_padding(pad);
    printf("║  Name      : %-44s  ║\n", fullname);

    print_padding(pad);
    printf("║  Username  : %-44s  ║\n", me->username);

    print_padding(pad);
    printf("║  Role      : %-44s  ║\n", me->role);

    print_padding(pad);
    printf("║  Program   : %-44s  ║\n", me->program);

    print_padding(pad);
    printf("║  Email     : %-44s  ║\n", me->email);

    print_padding(pad);
    printf("║  Contact   : %-44s  ║\n", me->contact);

    print_padding(pad);
    printf("╚════════════════════════════════════════════════════════════╝\n");

    printf("\n");
    center_println("Press any key to return...");
    _getch();

    free(arr);
}


/* ============================================================
   EDIT PROFILE
   Updates firstname, lastname, email, contact
   ============================================================ */
void edit_profile_c(const char *username) {
    int cnt = 0;
    Account *arr = load_accounts(&cnt);
    int idx = -1;

    for (int i = 0; i < cnt; ++i) {
        if (strcmp(arr[i].username, username) == 0) {
            idx = i;
            break;
        }
    }

    if (idx < 0) {
        clearScreen(); center_println("User not found."); system("pause");
        free(arr);
        return;
    }

    FieldDesc fd[4];
    strcpy(fd[0].label, "First Name");  fd[0].buf = arr[idx].firstname; fd[0].buflen = sizeof(arr[idx].firstname); fd[0].mask = 0;
    strcpy(fd[1].label, "Last Name");   fd[1].buf = arr[idx].lastname;  fd[1].buflen = sizeof(arr[idx].lastname);  fd[1].mask = 0;
    strcpy(fd[2].label, "Email");       fd[2].buf = arr[idx].email;     fd[2].buflen = sizeof(arr[idx].email);     fd[2].mask = 0;
    strcpy(fd[3].label, "Contact");     fd[3].buf = arr[idx].contact;   fd[3].buflen = sizeof(arr[idx].contact);   fd[3].mask = 0;

    if (!edit_fields_in_box("EDIT PROFILE", fd, 4)) {
        clearScreen(); center_println("Cancelled."); system("pause");
        free(arr);
        return;
    }

    if (!is_digits_only(arr[idx].contact)) {
        clearScreen(); center_println("Contact must be digits only."); system("pause");
        free(arr);
        return;
    }

    save_all_accounts(arr, cnt);
    free(arr);

    loading_screen();
    clearScreen(); center_println("Profile updated successfully."); system("pause");
}


/* ============================================================
   CHANGE PASSWORD
   Asks for current password first, then new password
   ============================================================ */
void change_password_c(const char *username) {
    char current[FIELD_LEN] = {0}, newpw[FIELD_LEN] = {0};

    FieldDesc fd[2];
    strcpy(fd[0].label, "Current Password"); fd[0].buf = current; fd[0].buflen = sizeof(current); fd[0].mask = 1;
    strcpy(fd[1].label, "New Password");     fd[1].buf = newpw;  fd[1].buflen = sizeof(newpw);   fd[1].mask = 1;

    if (!edit_fields_in_box("CHANGE PASSWORD", fd, 2)) return;

    int cnt = 0;
    Account *arr = load_accounts(&cnt);
    int idx = -1;

    for (int i = 0; i < cnt; ++i) {
        if (strcmp(arr[i].username, username) == 0) {
            idx = i;
            break;
        }
    }

    if (idx < 0) {
        clearScreen(); center_println("User not found."); system("pause");
        free(arr);
        return;
    }

    if (strcmp(arr[idx].password, current) != 0) {
        clearScreen(); center_println("Incorrect current password."); system("pause");
        free(arr);
        return;
    }

    strncpy(arr[idx].password, newpw, FIELD_LEN-1);

    save_all_accounts(arr, cnt);
    free(arr);

    loading_screen();
    clearScreen(); center_println("Password updated successfully."); system("pause");
}


/* ============================================================
   DELETE ACCOUNT
   Asks for password confirmation.
   Returns 1 if deleted, 0 if cancelled.
   ============================================================ */
int delete_account_c(const char *username) {
    char pw[FIELD_LEN] = {0};

    FieldDesc fd[1];
    strcpy(fd[0].label, "Confirm Password"); fd[0].buf = pw; fd[0].buflen = sizeof(pw); fd[0].mask = 1;

    if (!edit_fields_in_box("DELETE ACCOUNT", fd, 1)) return 0;

    /* Load accounts */
    int cnt = 0;
    Account *arr = load_accounts(&cnt);
    int idx = -1;

    for (int i = 0; i < cnt; ++i) {
        if (strcmp(arr[i].username, username) == 0) {
            idx = i;
            break;
        }
    }

    if (idx < 0) {
        clearScreen(); center_println("User not found."); system("pause");
        free(arr);
        return 0;
    }

    if (strcmp(arr[idx].password, pw) != 0) {
        clearScreen(); center_println("Incorrect password."); system("pause");
        free(arr);
        return 0;
    }

    /* Shift accounts upward to delete */
    for (int i = idx; i < cnt - 1; ++i) {
        arr[i] = arr[i + 1];
    }

    save_all_accounts(arr, cnt - 1);
    free(arr);

    clearScreen(); center_println("Account deleted successfully."); system("pause");
    return 1;
}


/* ============================================================
   SIGN OUT
   Simply returns to main menu
   ============================================================ */
void sign_out_c() {
    clearScreen();
    center_println("Signing out...");
    Sleep(700);
}

void student_menu_c(const char *username, const char *program) {
    while (1) {
        clearScreen();
        draw_box_top();
        draw_box_centered_text("STUDENT MENU");
        draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) Profile");
        draw_box_item("2) About");
        draw_box_item("3) Weekly Class Schedule");
        draw_box_item("4) Request Evaluation/Certificate");
        draw_box_item("5) Enrollment");
        draw_box_item("0) Back to Main Menu");
        draw_box_bottom();

        int ch = _getch();
        printf("%c\n", ch);

        /* ========================================================
                         PROFILE MENU (Improved)
           ======================================================== */
        if (ch == '1') {
            while (1) {
                clearScreen();
                draw_box_top();
                draw_box_centered_text("PROFILE MENU");
                draw_box_bottom();
                printf("\n");

                draw_box_top();
                draw_box_item("1) View Profile");
                draw_box_item("2) Edit Profile");
                draw_box_item("3) Change Password");
                draw_box_item("4) Delete Account");
                draw_box_item("5) Sign Out");
                draw_box_item("0) Back");
                draw_box_bottom();

                int p = _getch();

                if (p == '0') {
                    break; // return to student menu
                }
                else if (p == '1') {
                    view_profile_c(username);
                }
                else if (p == '2') {
                    edit_profile_c(username);
                }
                else if (p == '3') {
                    change_password_c(username);
                }
                else if (p == '4') {
                    /* Delete account → return to main menu */
                    if (delete_account_c(username)) {
                        loading_screen();
                        return;  
                    }
                }
                else if (p == '5') {
                    /* Sign-out inside profile */
                    sign_out_c();
                    loading_screen();
                    return;  
                }
            }
        }

        /* ========================================================
                              ABOUT
           ======================================================== */
       else if (ch == '2') {
    mission_vision_screen();
	}
        /* ========================================================
                         WEEKLY CLASS SCHEDULE
           ======================================================== */
        else if (ch == '3') {
    show_weekly_schedule(program);
	}


        /* ========================================================
                     PRIVATE REQUEST / EVALUATION
           ======================================================== */
        else if (ch == '4') {

    while (1) {
        clearScreen();
        draw_box_top();
        draw_box_centered_text("REQUEST EVALUATION / CERTIFICATE");
        draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) Evaluation");
        draw_box_item("2) Certificate of Enrollment");
        draw_box_item("3) Good Moral");
        draw_box_item("4) Transcript of Records (TOR)");
        draw_box_item("5) Honorable Dismissal");
        draw_box_item("0) Back");
        draw_box_bottom();

        int rc = _getch();

        if (rc == '0') break;

        char req_type[FIELD_LEN] = {0};

        if (rc == '1') strcpy(req_type, "Evaluation");
        else if (rc == '2') strcpy(req_type, "Certificate of Enrollment");
        else if (rc == '3') strcpy(req_type, "Good Moral");
        else if (rc == '4') strcpy(req_type, "Transcript of Records");
        else if (rc == '5') strcpy(req_type, "Honorable Dismissal");
        else continue;

        FILE *f = fopen(PRIVATE_REQUESTS_FILE, "a");
        char ts[64];
        timestamp_now(ts, sizeof(ts));

        if (f) {
            fprintf(f, "%s,%s,%s\n", username, req_type, ts);
            fclose(f);
        }

        clearScreen();
        draw_box_top();
        draw_box_centered_text("REQUEST SENT");
        draw_box_bottom();
        center_println("Your request has been submitted to the Registrar.");
        system("pause");
    }
}

        /* ========================================================
                             ENROLLMENT SUBMENU
           ======================================================== */
        else if (ch == '5') {
            while (1) {
                clearScreen();
                draw_box_top();
                draw_box_centered_text("ENROLLMENT");
                draw_box_bottom();
                printf("\n");

                draw_box_top();
                draw_box_item("1) View Requirements");
                draw_box_item("2) Online Enrollment");
                draw_box_item("0) Back");
                draw_box_bottom();

                int ec = _getch();

                if (ec == '0')
                    break;
                else if (ec == '1')
                    show_enrollment_requirements();
                else if (ec == '2')
                    online_enrollment_full(username);
            }
        }

        /* ========================================================
                           EXIT TO MAIN MENU
           ======================================================== */
        else if (ch == '0') {
            return;
        }
    }
}


/* ---------- Create / Login / Reset flows (kept from your file) ---------- */

void create_account_flow_c(void) {
    Account a; memset(&a,0,sizeof(a));
    FieldDesc fd[7];
    strcpy(fd[0].label, "First Name"); fd[0].buf = a.firstname; fd[0].buflen = sizeof(a.firstname); fd[0].mask = 0;
    strcpy(fd[1].label, "Last Name");  fd[1].buf = a.lastname;  fd[1].buflen = sizeof(a.lastname);  fd[1].mask = 0;
    strcpy(fd[2].label, "Username");   fd[2].buf = a.username;  fd[2].buflen = sizeof(a.username);  fd[2].mask = 0;
    strcpy(fd[3].label, "Password");   fd[3].buf = a.password;  fd[3].buflen = sizeof(a.password);  fd[3].mask = 1;
    strcpy(fd[4].label, "Role (Student/Teacher/Registrar/Admin)"); fd[4].buf = a.role; fd[4].buflen = sizeof(a.role); fd[4].mask = 0;
    strcpy(fd[5].label, "Email"); fd[5].buf = a.email; fd[5].buflen = sizeof(a.email); fd[5].mask = 0;
    strcpy(fd[6].label, "Contact"); fd[6].buf = a.contact; fd[6].buflen = sizeof(a.contact); fd[6].mask = 0;

    FieldDesc initial_fd[5];
    strcpy(initial_fd[0].label, "First Name"); initial_fd[0].buf = a.firstname; initial_fd[0].buflen = sizeof(a.firstname); initial_fd[0].mask = 0;
    strcpy(initial_fd[1].label, "Last Name");  initial_fd[1].buf = a.lastname;  initial_fd[1].buflen = sizeof(a.lastname);  initial_fd[1].mask = 0;
    strcpy(initial_fd[2].label, "Username");   initial_fd[2].buf = a.username;  initial_fd[2].buflen = sizeof(a.username);  initial_fd[2].mask = 0;
    strcpy(initial_fd[3].label, "Password");   initial_fd[3].buf = a.password;  initial_fd[3].buflen = sizeof(a.password);  initial_fd[3].mask = 1;
    strcpy(initial_fd[4].label, "Role (Student/Teacher/Registrar/Admin)"); initial_fd[4].buf = a.role; initial_fd[4].buflen = sizeof(a.role); initial_fd[4].mask = 0;

    if (!edit_fields_in_box("CREATE ACCOUNT - PART 1", initial_fd, 5)) { clearScreen(); center_println("Canceled."); system("pause"); return; }

    trim_whitespace(a.role);
    char role_lc[FIELD_LEN]; memset(role_lc,0,sizeof(role_lc));
    for (size_t i=0;i<strlen(a.role) && i < sizeof(role_lc)-1;++i) role_lc[i] = (char)tolower((unsigned char)a.role[i]);
    role_lc[strlen(a.role)] = '\0';

    if (strcmp(role_lc, "student")==0) {
        FieldDesc fd2[3];
        strcpy(fd2[0].label, "Program (BSCS/BSOA/BTVTED)"); fd2[0].buf = a.program; fd2[0].buflen = sizeof(a.program); fd2[0].mask = 0;
        strcpy(fd2[1].label, "Email"); fd2[1].buf = a.email; fd2[1].buflen = sizeof(a.email); fd2[1].mask = 0;
        strcpy(fd2[2].label, "Contact"); fd2[2].buf = a.contact; fd2[2].buflen = sizeof(a.contact); fd2[2].mask = 0;
        if (!edit_fields_in_box("CREATE ACCOUNT - PART 2", fd2, 3)) { clearScreen(); center_println("Canceled."); system("pause"); return; }
        if (!a.program[0]) { clearScreen(); center_println("Program is required for students."); system("pause"); return; }
    } else {
        strncpy(a.program, "N/A", sizeof(a.program)-1);
        FieldDesc fd2[2];
        strcpy(fd2[0].label, "Email"); fd2[0].buf = a.email; fd2[0].buflen = sizeof(a.email); fd2[0].mask = 0;
        strcpy(fd2[1].label, "Contact"); fd2[1].buf = a.contact; fd2[1].buflen = sizeof(a.contact); fd2[1].mask = 0;
        if (!edit_fields_in_box("CREATE ACCOUNT - PART 2", fd2, 2)) { clearScreen(); center_println("Canceled."); system("pause"); return; }
    }

    if (!a.username[0] || !a.password[0]) { clearScreen(); center_println("Username and password required."); system("pause"); return; }
    if (!is_digits_only(a.contact)) { clearScreen(); center_println("Contact must be digits only."); system("pause"); return; }
    if (username_exists(a.username)) { clearScreen(); center_println("Username already exists."); system("pause"); return; }

    if (strcmp(role_lc, "student")==0) strcpy(a.role, "Student");
    else if (strcmp(role_lc, "teacher")==0) strcpy(a.role, "Teacher");
    else if (strcmp(role_lc, "registrar")==0) strcpy(a.role, "Registrar");
    else if (strcmp(role_lc, "admin")==0 || strcmp(role_lc, "administrator")==0) strcpy(a.role, "Admin");

    if (!append_account(&a)) { clearScreen(); center_println("Failed to save account."); system("pause"); return; }
    loading_screen();
    clearScreen(); center_println("Account created successfully."); system("pause");
}
void login_flow_c(void) {
    char user[FIELD_LEN] = {0};
    char pass[FIELD_LEN] = {0};

    FieldDesc fd[2];
    strcpy(fd[0].label, "Username");
    fd[0].buf = user;
    fd[0].buflen = sizeof(user);
    fd[0].mask = 0;

    strcpy(fd[1].label, "Password");
    fd[1].buf = pass;
    fd[1].buflen = sizeof(pass);
    fd[1].mask = 1;

    if (!edit_fields_in_box("LOGIN", fd, 2))
        return;

    Account a;
    memset(&a, 0, sizeof(a));

    if (!validate_login(user, pass, &a)) {
        clearScreen();
        center_println("Login failed.");
        system("pause");
        return;
    }

    loading_screen();

    /* normalize role */
    trim_whitespace(a.role);
    char role_lc[FIELD_LEN] = {0};
    for (size_t i = 0; i < strlen(a.role) && i < sizeof(role_lc) - 1; i++) {
        role_lc[i] = (char)tolower((unsigned char)a.role[i]);
    }
    role_lc[strlen(a.role)] = '\0';

    /* role routing */
    if (strcmp(role_lc, "student") == 0) {
        student_menu_c(a.username, a.program);
    }
    else if (strcmp(role_lc, "teacher") == 0 || strcmp(role_lc, "faculty") == 0) {
        teacher_menu_c(a.username, a.program);
    }
    else if (strcmp(role_lc, "registrar") == 0) {
        registrar_menu_c(a.username);
    }
    else if (strcmp(role_lc, "admin") == 0 || strcmp(role_lc, "administrator") == 0) {
        admin_menu_c(a.username);
    }
    else {
        /* fallback safety */
        student_menu_c(a.username, a.program);
    }
}

void forgot_password_flow_c(void) {
    char user[FIELD_LEN] = {0}, npw[FIELD_LEN] = {0};
    FieldDesc fd[2];
    strcpy(fd[0].label, "Username"); fd[0].buf = user; fd[0].buflen = sizeof(user); fd[0].mask = 0;
    strcpy(fd[1].label, "New Password"); fd[1].buf = npw; fd[1].buflen = sizeof(npw); fd[1].mask = 1;
    if (!edit_fields_in_box("RESET PASSWORD", fd, 2)) return;
    int cnt = 0; Account *arr = load_accounts(&cnt); int found = 0;
    for (int i = 0; i < cnt; ++i) if (strcmp(arr[i].username, user) == 0) { strncpy(arr[i].password, npw, FIELD_LEN-1); arr[i].password[FIELD_LEN-1] = 0; found = 1; break; }
    if (!found) { free(arr); clearScreen(); center_println("Username not found."); system("pause"); return; }
    save_all_accounts(arr, cnt); free(arr); clearScreen(); center_println("Password updated."); system("pause");
}

/* ---------- Main ---------- */

int main_menu_screen(void) {
    clearScreen();

    draw_box_top();
    draw_box_centered_text("PHILTECH SCHOOL MANAGEMENT");
    draw_box_centered_text("MAIN MENU");
    draw_box_bottom();
    printf("\n");

    draw_box_top();
    draw_box_item("1) Login");
    draw_box_item("2) Create Account");
    draw_box_item("3) Forgot Password");
    draw_box_item("0) Exit");
    draw_box_bottom();

    int ch = _getch();
    return ch;
}
void teacher_view_schedule(void) {
    system("mode con: cols=150 lines=90");
    clearScreen();

    printf("╔════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                      TEACHER WEEKLY SCHEDULE                                                               ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║    TIME     │        MON         │        TUE         │        WED         │        THU         │        FRI         │         SAT         ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 07:00–08:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:00–08:45 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 08:45–09:00 │                                          B R E A K   T I M E                                                                 ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 09:00–10:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:00–10:45 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 10:45–11:15 │                                          L U N C H   B R E A K                                                               ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 11:15–12:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 12:00–01:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 01:00–02:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:00–02:45 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 02:45–03:00 │                                          B R E A K   T I M E                                                                 ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 03:00–04:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:00–04:45 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 04:45–05:15 │                                          B R E A K   T I M E                                                                 ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 05:15–06:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 06:00–07:00 │                    │                    │                    │                    │                    │                     ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n\n");

    center_println("Press any key to return...");
    _getch();
}
void admin_menu_c(const char *username) {
    while (1) {
        clearScreen();
        draw_box_top();
        draw_box_centered_text("ADMIN CONTROL PANEL");
        draw_box_centered_text(username);
        draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) Manage All Accounts");
        draw_box_item("2) View All Attendance");
        draw_box_item("3) View Student Records");
        draw_box_item("4) View All Schedules");
        draw_box_item("5) View / Edit Class Lists");
        draw_box_item("0) Logout");
        draw_box_bottom();

        int ch = _getch();
        if (ch == '0') break;
        else if (ch == '1') admin_manage_accounts();
        else if (ch == '2') admin_view_all_attendance();
        else if (ch == '3') admin_view_student_records();
        else if (ch == '4') admin_view_all_schedules();
        else if (ch == '5') {
            /* reuse existing classlist editors */
            edit_classlist_bscs();
            edit_classlist_bsoa();
            edit_classlist_btvted();
        }
    }
}
void admin_manage_accounts(void) {
    int count = 0;
    Account *acc = load_accounts(&count);
    if (!acc || count == 0) {
        clearScreen();
        center_println("No accounts found.");
        system("pause");
        return;
    }

    int page = 0;
    int total_pages = (count + PAGE_SIZE - 1) / PAGE_SIZE;

    while (1) {
        admin_draw_table_header(
            "ADMIN • ALL USER ACCOUNTS",
            "Username", 14,
            "Name",     22,
            "Role",     12,
            "Program",  10
        );

        int start = page * PAGE_SIZE;
        int end   = start + PAGE_SIZE;
        if (end > count) end = count;

        for (int i = start; i < end; i++) {
            char fullname[64];
            snprintf(fullname, sizeof(fullname), "%s %s",
                     acc[i].firstname, acc[i].lastname);

            admin_draw_table_row(
                14, acc[i].username,
                22, fullname,
                12, acc[i].role,
                10, acc[i].program
            );
        }

        admin_draw_paginated_footer(page, total_pages);

        int ch = _getch();
        if ((ch == 'n' || ch == 'N') && page < total_pages - 1)
            page++;
        else if ((ch == 'p' || ch == 'P') && page > 0)
            page--;
        else if (ch == 'q' || ch == 'Q')
            break;
    }

    free(acc);
}


void admin_view_all_attendance(void) {
    admin_draw_table_header(
        "ADMIN • ATTENDANCE SUMMARY",
        "Name",     30,
        "Status",   12,
        "Date",     18,
        "Program",  8
    );

    const char *files[] = {
        ATTENDANCE_BSCS_FILE,
        ATTENDANCE_BSOA_FILE,
        ATTENDANCE_BTVTED_FILE
    };
    const char *prog[] = { "BSCS", "BSOA", "BTvTED" };

    for (int f = 0; f < 3; f++) {
        FILE *fp = fopen(files[f], "r");
        if (!fp) continue;

        char line[512];
        while (fgets(line, sizeof(line), fp)) {
            trim_newline(line);

            char *name = strtok(line, "|");
            char *stat = strtok(NULL, "|");
            char *date = strtok(NULL, "|");

            if (name && stat && date) {
                admin_draw_table_row(
                    30, name,
                    12, stat,
                    18, date,
                    8,  prog[f]
                );
            }
        }
        fclose(fp);
    }

    admin_draw_table_footer(30 + 12 + 18 + 8 + 13);
}

void admin_view_student_records(void) {
    FILE *f = fopen(STUDENT_RECORDS_FILE, "r");
    if (!f) {
        clearScreen();
        center_println("No student records found.");
        system("pause");
        return;
    }

    char records[500][4][64];
    int count = 0;
    char line[256];

    fgets(line, sizeof(line), f); // skip header

    while (fgets(line, sizeof(line), f) && count < 500) {
        trim_newline(line);

        char *u = strtok(line, ",");
        char *p = strtok(NULL, ",");
        char *s = strtok(NULL, ",");
        char *b = strtok(NULL, ",");

        if (u && p && s && b) {
            strcpy(records[count][0], u);
            strcpy(records[count][1], p);
            strcpy(records[count][2], s);
            strcpy(records[count][3], b);
            count++;
        }
    }
    fclose(f);

    int page = 0;
    int total_pages = (count + PAGE_SIZE - 1) / PAGE_SIZE;

    while (1) {
        admin_draw_table_header(
            "ADMIN • STUDENT RECORDS",
            "Username", 14,
            "Program",  12,
            "Status",   12,
            "Balance",  12
        );

        int start = page * PAGE_SIZE;
        int end = start + PAGE_SIZE;
        if (end > count) end = count;

        for (int i = start; i < end; i++) {
            admin_draw_table_row(
                14, records[i][0],
                12, records[i][1],
                12, records[i][2],
                12, records[i][3]
            );
        }

        admin_draw_paginated_footer(page, total_pages);

        int ch = _getch();
        if ((ch == 'n' || ch == 'N') && page < total_pages - 1)
            page++;
        else if ((ch == 'p' || ch == 'P') && page > 0)
            page--;
        else if (ch == 'q' || ch == 'Q')
            break;
    }
}


void admin_view_all_schedules(void) {
    while (1) {
        clearScreen();
        draw_box_top();
        draw_box_centered_text("VIEW ALL PROGRAM SCHEDULES");
        draw_box_bottom();
        printf("\n");

        draw_box_top();
        draw_box_item("1) BSCS Schedule");
        draw_box_item("2) BSOA Schedule");
        draw_box_item("3) BTvTED Schedule");
        draw_box_item("0) Back");
        draw_box_bottom();

        int ch = _getch();

        if (ch == '0') break;
        else if (ch == '1') {
            show_bscs_schedule();
        }
        else if (ch == '2') {
            show_bsoa_schedule();
        }
        else if (ch == '3') {
            show_btvted_schedule();
        }
    }
}


int main(void) {
    set_console_theme();
    enable_utf8_console();

    ensure_file(ACCOUNTS_FILE, "firstname,lastname,username,password,role,program,email,contact");
    ensure_file(STUDENT_RECORDS_FILE, "username,program,status,balance");
    ensure_file(PRIVATE_REQUESTS_FILE, "username,request,timestamp");

    init_classlist_if_missing();
    loading_screen();

    while (1) {
        int ch = main_menu_screen();

        if (ch == '0' || ch == 'x' || ch == 'X') {
            break;
        }
        else if (ch == '1') {
            login_flow_c();
        }
        else if (ch == '2') {
            create_account_flow_c();
        }
        else if (ch == '3') {
            forgot_password_flow_c();
        }
    }

    clearScreen();
    center_println("Goodbye!");
    return 0;
}

/* PATCHES ADDED */


/* === PATCH A: Added definitions and prototypes === */

void init_classlist_bsoa_if_missing(void);
char **load_classlist_bsoa(int *out_count);

void registrar_view_my_attendance(const char *username)
{
    FILE *fp = fopen("attendance_registrar.csv", "r");
    if (!fp) {
        clearScreen();
        center_println("No attendance records found.");
        system("pause");
        return;
    }

    clearScreen();
    draw_box_top();
    draw_box_centered_text("REGISTRAR ATTENDANCE LOG");
    draw_box_bottom();
    printf("\n");

    int pad = box_pad();

    print_padding(pad);
    printf("╔════╦════════════╦════════════╦════════════╗\n");
    print_padding(pad);
    printf("║ NO ║ DATE       ║ TIME       ║ STATUS     ║\n");
    print_padding(pad);
    printf("╠════╬════════════╬════════════╬════════════╣\n");

    char user[64], datetime[64], status[32];
    int no = 1;

    while (fscanf(fp, "%[^,],%[^,],%[^\n]\n",
                  user, datetime, status) == 3)
    {
        if (strcmp(user, username) == 0) {
            char date[16], timep[16];
            sscanf(datetime, "%s %s", date, timep);

            print_padding(pad);
            printf("║ %-2d ║ %-10s ║ %-10s ║ %-10s ║\n",
                   no++, date, timep, status);
        }
    }

    print_padding(pad);
    printf("╚════╩════════════╩════════════╩════════════╝\n");

    fclose(fp);
    center_println("Press any key to return...");
    _getch();
}

void registrar_student_records_menu(void)
{
    clearScreen();
    center_println("Student records module not implemented yet.");
    system("pause");
}


