#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define USER_FILE    "user.bin"
#define COMMITS_FILE "commits.bin"
#define TASKS_FILE   "tasks.bin"

struct UserConfig {
    char author[50];
    char last_file[50];
};

struct Commit {
    int id;
    char author[50];
    char filename[50];
    char message[100];
    int lines_added;
    int lines_deleted;
    int task_id;
    char timestamp[30];
    char content[4000];
};

struct Task {
    int id;
    char title[100];
    char author[50];
    char status[20];
    int commit_id;
};

/* Input helpers */
void ask_text(char *prompt, char *answer, int max_len);
int ask_number(char *prompt);

/* User & display helpers (struct pointers using ->) */
void set_author(char *name);
void get_last_file(char *filename);
void show_commit(struct Commit *c);
void show_task(struct Task *t);

/* Version Control (commits.bin) */
void commit_file(char *filename, char *message, int task_id);
void view_commits(char *filter_author);
void check_diff(char *filename);

/* Tasks (tasks.bin) */
void add_task(char *title);
void mark_task_done(int task_id);
void view_tasks(void);

#endif
