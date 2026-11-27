#include "functions.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void ask_text(char *prompt, char *answer, int max_len) {
    printf("%s", prompt);
    if (fgets(answer, max_len, stdin) == NULL) {
        answer[0] = '\0';
        return;
    }
    int len = strlen(answer);
    if (len > 0 && answer[len - 1] == '\n') {
        answer[len - 1] = '\0';
    }
}

int ask_number(char *prompt) {
    char text[32];
    printf("%s", prompt);
    if (fgets(text, 32, stdin) == NULL) {
        return 0;
    }
    if (text[0] == '\n') {
        return -1;
    }
    return atoi(text);
}

void get_time_str(char *time_text) {
    time_t now = time(NULL);
    char *t = ctime(&now);
    if (t != NULL) {
        strcpy(time_text, t);
        int len = strlen(time_text);
        if (len > 0 && time_text[len - 1] == '\n') {
            time_text[len - 1] = '\0';
        }
    } else {
        strcpy(time_text, "unknown");
    }
}

int read_file_text(char *filename, char *text) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return -1;

    char line[256];
    text[0] = '\0';
    while (fgets(line, 256, fp) != NULL) {
        if ((int)(strlen(text) + strlen(line)) < 3999) {
            strcat(text, line);
        }
    }
    fclose(fp);
    return 0;
}

/* ============================================================================
 * Saved Author & Last File (user.bin)
 * ============================================================================ */

void load_config(struct UserConfig *cfg) {
    cfg->author[0] = '\0';
    cfg->last_file[0] = '\0';
    FILE *fp = fopen(USER_FILE, "rb");
    if (fp != NULL) {
        fread(cfg, sizeof(struct UserConfig), 1, fp);
        fclose(fp);
    }
}

void save_config(struct UserConfig *cfg) {
    FILE *fp = fopen(USER_FILE, "wb");
    if (fp != NULL) {
        fwrite(cfg, sizeof(struct UserConfig), 1, fp);
        fclose(fp);
    }
}

void set_author(char *name) {
    struct UserConfig cfg;
    load_config(&cfg);
    strcpy(cfg.author, name);
    save_config(&cfg);
    printf("Author set to: %s\n", cfg.author);
}

void get_saved_author(char *author) {
    struct UserConfig cfg;
    load_config(&cfg);
    if (cfg.author[0] != '\0') {
        strcpy(author, cfg.author);
        return;
    }
    ask_text("Enter your author name (saved once): ", author, 50);
    if (author[0] == '\0') strcpy(author, "User");
    strcpy(cfg.author, author);
    save_config(&cfg);
}

void get_last_file(char *filename) {
    struct UserConfig cfg;
    load_config(&cfg);
    strcpy(filename, cfg.last_file);
}

void pick_filename(char *input, char *out_name) {
    struct UserConfig cfg;
    load_config(&cfg);

    if (input != NULL && input[0] != '\0') {
        strcpy(out_name, input);
    } else if (cfg.last_file[0] != '\0') {
        strcpy(out_name, cfg.last_file);
    } else {
        ask_text("Filename: ", out_name, 50);
    }

    if (out_name[0] != '\0') {
        strcpy(cfg.last_file, out_name);
        save_config(&cfg);
    }
}

/* ============================================================================
 * Line-by-Line Diff (Added, Deleted & Modified Lines)
 * ============================================================================ */

int split_lines(char *text, char lines[][200], int max_lines) {
    int count = 0;
    int i = 0;
    while (text[i] != '\0' && count < max_lines) {
        int j = 0;
        while (text[i] != '\0' && text[i] != '\n') {
            if (text[i] != '\r' && j < 199) {
                lines[count][j++] = text[i];
            }
            i++;
        }
        lines[count][j] = '\0';
        count++;
        if (text[i] == '\n') i++;
    }
    return count;
}

void count_line_changes(char *old_text, char *new_text, int *added, int *deleted) {
    char old_lines[100][200];
    char new_lines[100][200];
    int n1 = split_lines(old_text, old_lines, 100);
    int n2 = split_lines(new_text, new_lines, 100);

    int used[100] = {0};
    int matched = 0;
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            if (used[j] == 0 && strcmp(old_lines[i], new_lines[j]) == 0) {
                used[j] = 1;
                matched++;
                break;
            }
        }
    }

    *deleted = n1 - matched;
    *added = n2 - matched;
}

int find_last_commit(char *filename, char *old_text) {
    old_text[0] = '\0';
    int count = 0;
    FILE *fp = fopen(COMMITS_FILE, "rb");
    if (fp != NULL) {
        struct Commit c;
        while (fread(&c, sizeof(struct Commit), 1, fp) == 1) {
            count++;
            if (strcmp(c.filename, filename) == 0) {
                strcpy(old_text, c.content);
            }
        }
        fclose(fp);
    }
    return count;
}

/* ============================================================================
 * Display & Version Control Commands
 * ============================================================================ */

void show_commit(struct Commit *c) {
    printf("#%d | Author: %s | File: %s | +%d / -%d lines | %s\n",
           c->id, c->author, c->filename, c->lines_added, c->lines_deleted, c->timestamp);
    printf("   Message: %s", c->message);
    if (c->task_id > 0) printf(" (Task #%d)", c->task_id);
    printf("\n");
}

void show_task(struct Task *t) {
    printf("#%d [%s] Owner: %s", t->id, t->status, t->author);
    if (t->commit_id > 0) printf(" | Commit #%d", t->commit_id);
    printf(" - %s\n", t->title);
}

void commit_file(char *filename, char *message, int task_id) {
    char target[50];
    pick_filename(filename, target);

    char new_text[4000];
    if (read_file_text(target, new_text) < 0) {
        printf("Error: File '%s' not found.\n", target);
        return;
    }

    char author[50];
    get_saved_author(author);

    char old_text[4000];
    int total = find_last_commit(target, old_text);

    if (new_text[0] == '\0') {
        printf("Warning: '%s' is empty on disk (make sure to save the file first!).\n", target);
    } else if (strcmp(old_text, new_text) == 0) {
        printf("Note: '%s' has no changes since the last commit (did you save your edits?).\n", target);
    }

    struct Commit c;
    c.id = total + 1;
    strcpy(c.author, author);
    strcpy(c.filename, target);
    strcpy(c.message, message);
    c.task_id = (task_id > 0) ? task_id : 0;
    get_time_str(c.timestamp);
    strcpy(c.content, new_text);
    count_line_changes(old_text, new_text, &c.lines_added, &c.lines_deleted);

    FILE *fp = fopen(COMMITS_FILE, "ab");
    if (fp == NULL) return;
    fwrite(&c, sizeof(struct Commit), 1, fp);
    fclose(fp);

    if (c.task_id > 0) {
        struct Task list[100];
        int n = 0;
        FILE *tfp = fopen(TASKS_FILE, "rb");
        if (tfp != NULL) {
            while (n < 100 && fread(&list[n], sizeof(struct Task), 1, tfp) == 1) {
                if (list[n].id == c.task_id) list[n].commit_id = c.id;
                n++;
            }
            fclose(tfp);
            tfp = fopen(TASKS_FILE, "wb");
            if (tfp != NULL) {
                fwrite(list, sizeof(struct Task), n, tfp);
                fclose(tfp);
            }
        }
    }

    show_commit(&c);
}

void view_commits(char *filter_author) {
    FILE *fp = fopen(COMMITS_FILE, "rb");
    if (fp == NULL) {
        printf("No commits yet.\n");
        return;
    }

    struct Commit c;
    int found = 0;
    printf("\n=== Commits ===\n");
    while (fread(&c, sizeof(struct Commit), 1, fp) == 1) {
        if (filter_author == NULL || filter_author[0] == '\0' ||
            strcmp(c.author, filter_author) == 0) {
            show_commit(&c);
            found++;
        }
    }
    if (found == 0) printf("No matching commits.\n");
    printf("\n");
    fclose(fp);
}

void check_diff(char *filename) {
    char target[50];
    pick_filename(filename, target);

    char new_text[4000];
    if (read_file_text(target, new_text) < 0) {
        printf("Error: File '%s' not found.\n", target);
        return;
    }

    char old_text[4000];
    find_last_commit(target, old_text);

    int added = 0, deleted = 0;
    count_line_changes(old_text, new_text, &added, &deleted);
    printf("Diff for '%s': Lines added = %d, Lines deleted = %d\n", target, added, deleted);
}

/* ============================================================================
 * Tasks (tasks.bin) - Add, View, Mark Done
 * ============================================================================ */

void add_task(char *title) {
    char author[50];
    get_saved_author(author);

    int count = 0;
    FILE *rfp = fopen(TASKS_FILE, "rb");
    if (rfp != NULL) {
        struct Task temp;
        while (fread(&temp, sizeof(struct Task), 1, rfp) == 1) count++;
        fclose(rfp);
    }

    struct Task t;
    t.id = count + 1;
    strcpy(t.title, title);
    strcpy(t.author, author);
    strcpy(t.status, "OPEN");
    t.commit_id = 0;

    FILE *wfp = fopen(TASKS_FILE, "ab");
    if (wfp == NULL) return;
    fwrite(&t, sizeof(struct Task), 1, wfp);
    fclose(wfp);

    show_task(&t);
}

void mark_task_done(int task_id) {
    struct Task list[100];
    int n = 0, found = 0;

    FILE *rfp = fopen(TASKS_FILE, "rb");
    if (rfp == NULL) {
        printf("No tasks yet.\n");
        return;
    }
    while (n < 100 && fread(&list[n], sizeof(struct Task), 1, rfp) == 1) {
        if (list[n].id == task_id) {
            strcpy(list[n].status, "DONE");
            found = 1;
        }
        n++;
    }
    fclose(rfp);

    if (found == 0) {
        printf("Error: Task #%d not found.\n", task_id);
        return;
    }

    FILE *wfp = fopen(TASKS_FILE, "wb");
    if (wfp != NULL) {
        fwrite(list, sizeof(struct Task), n, wfp);
        fclose(wfp);
    }
    printf("Task #%d marked DONE.\n", task_id);
}

void view_tasks(void) {
    FILE *fp = fopen(TASKS_FILE, "rb");
    if (fp == NULL) {
        printf("No tasks yet.\n");
        return;
    }

    struct Task t;
    int count = 0;
    printf("\n=== Tasks ===\n");
    while (fread(&t, sizeof(struct Task), 1, fp) == 1) {
        show_task(&t);
        count++;
    }
    if (count == 0) printf("No tasks yet.\n");
    printf("\n");
    fclose(fp);
}
