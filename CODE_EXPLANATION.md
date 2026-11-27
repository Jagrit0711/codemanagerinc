# Line-by-Line Code Explanation

This guide explains **every single line** in the project:
1. [functions.h](file:///Users/zylon/Documents/mygit-c/functions.h) (Lines 1–53)
2. [functions.c](file:///Users/zylon/Documents/mygit-c/functions.c) (Lines 1–384)
3. [main.c](file:///Users/zylon/Documents/mygit-c/main.c) (Lines 1–134)
4. [Makefile](file:///Users/zylon/Documents/mygit-c/Makefile) (Lines 1–19)

*(Blank lines used purely for spacing are noted so every line number lines up with your editor.)*

---

## 1. `functions.h` (Lines 1–53)

### Header Guard & Binary Filenames (Lines 1–7)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 1 | `#ifndef FUNCTIONS_H` | Header guard start: checks if `FUNCTIONS_H` has not been defined yet so this file is never included twice. |
| 2 | `#define FUNCTIONS_H` | Defines `FUNCTIONS_H` to mark that this header has been included. |
| 3 | *(blank)* | Visual spacing. |
| 4 | `#define USER_FILE "user.bin"` | Macro constant for the binary file that stores the saved author name and last filename. |
| 5 | `#define COMMITS_FILE "commits.bin"` | Macro constant for the binary file that stores all `struct Commit` records. |
| 6 | `#define TASKS_FILE "tasks.bin"` | Macro constant for the binary file that stores all `struct Task` records. |
| 7 | *(blank)* | Visual spacing. |

### `struct UserConfig` (Lines 8–12)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 8 | `struct UserConfig {` | Starts defining a structure to remember the active user and file. |
| 9 | `char author[50];` | Character array storing the saved author name (up to 49 characters + `'\0'`). |
| 10 | `char last_file[50];` | Character array storing the most recently used filename. |
| 11 | `};` | Ends `struct UserConfig`. |
| 12 | *(blank)* | Visual spacing. |

### `struct Commit` (Lines 13–24)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 13 | `struct Commit {` | Starts defining the structure representing one saved commit snapshot. |
| 14 | `int id;` | Unique sequential commit number (`1`, `2`, `3`, ...). |
| 15 | `char author[50];` | Name of the person who made this commit. |
| 16 | `char filename[50];` | Name of the file committed. |
| 17 | `char message[100];` | Commit description entered by the user. |
| 18 | `int lines_added;` | Number of lines added compared to the previous commit of this file. |
| 19 | `int lines_deleted;` | Number of lines removed compared to the previous commit of this file. |
| 20 | `int task_id;` | Linked task ID (`0` if no task was linked). |
| 21 | `char timestamp[30];` | Date/time string generated using `<time.h>`. |
| 22 | `char content[4000];` | Full text content of the file at commit time (used for line-by-line diff). |
| 23 | `};` | Ends `struct Commit`. |
| 24 | *(blank)* | Visual spacing. |

### `struct Task` (Lines 25–32)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 25 | `struct Task {` | Starts defining the structure representing a software task. |
| 26 | `int id;` | Unique sequential task ID (`1`, `2`, `3`, ...). |
| 27 | `char title[100];` | Description of the task. |
| 28 | `char author[50];` | Name of the person who created/owns the task. |
| 29 | `char status[20];` | Task status string (`"OPEN"` or `"DONE"`). |
| 30 | `int commit_id;` | ID of the commit linked to this task (`0` if not linked yet). |
| 31 | `};` | Ends `struct Task`. |
| 32 | *(blank)* | Visual spacing. |

### Function Prototypes (Lines 33–53)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 33 | `/* Input helpers */` | Comment labeling the input helper declarations. |
| 34 | `void ask_text(char *prompt, char *answer, int max_len);` | Prototype for reading a line of text safely from the user. |
| 35 | `int ask_number(char *prompt);` | Prototype for reading an integer from the user. |
| 36 | *(blank)* | Visual spacing. |
| 37 | `/* User & display helpers (struct pointers using ->) */` | Comment labeling user and display helper declarations. |
| 38 | `void set_author(char *name);` | Prototype for saving the author name in `user.bin`. |
| 39 | `void get_last_file(char *filename);` | Prototype for reading the last filename used from `user.bin`. |
| 40 | `void show_commit(struct Commit *c);` | Prototype for printing a `Commit` using a structure pointer (`->`). |
| 41 | `void show_task(struct Task *t);` | Prototype for printing a `Task` using a structure pointer (`->`). |
| 42 | *(blank)* | Visual spacing. |
| 43 | `/* Version Control (commits.bin) */` | Comment labeling version control function declarations. |
| 44 | `void commit_file(char *filename, char *message, int task_id);` | Prototype for committing a file to `commits.bin`. |
| 45 | `void view_commits(char *filter_author);` | Prototype for viewing all commits (`NULL`) or commits by one author. |
| 46 | `void check_diff(char *filename);` | Prototype for counting added and deleted lines in a file. |
| 47 | *(blank)* | Visual spacing. |
| 48 | `/* Tasks (tasks.bin) */` | Comment labeling task management declarations. |
| 49 | `void add_task(char *title);` | Prototype for adding a new task to `tasks.bin`. |
| 50 | `void mark_task_done(int task_id);` | Prototype for updating a task's status to `"DONE"`. |
| 51 | `void view_tasks(void);` | Prototype for displaying all tasks in `tasks.bin`. |
| 52 | *(blank)* | Visual spacing. |
| 53 | `#endif` | Closes the `#ifndef FUNCTIONS_H` header guard. |

---

## 2. `functions.c` (Lines 1–378)

### Includes & Basic Helpers (Lines 1–60)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 1 | `#include "functions.h"` | Includes our structs, macros, and function prototypes. |
| 2 | *(blank)* | Visual spacing. |
| 3 | `#include <stdio.h>` | Standard I/O library (`printf`, `fgets`, `fopen`, `fread`, `fwrite`, `fclose`). |
| 4 | `#include <stdlib.h>` | Standard library (`atoi` for converting string digits to `int`). |
| 5 | `#include <string.h>` | String functions (`strlen`, `strcpy`, `strcat`, `strcmp`). |
| 6 | `#include <time.h>` | Time functions (`time`, `ctime`, `time_t`). |
| 7 | *(blank)* | Visual spacing. |
| 8 | `void ask_text(char *prompt, char *answer, int max_len) {` | Defines `ask_text` to print a prompt and read text into `answer`. |
| 9 | `printf("%s", prompt);` | Prints the prompt text without a trailing newline. |
| 10 | `if (fgets(answer, max_len, stdin) == NULL) {` | Reads up to `max_len - 1` characters from keyboard (`stdin`); checks if input ended (`NULL`). |
| 11 | `answer[0] = '\0';` | Sets `answer` to an empty string if `fgets` returned `NULL`. |
| 12 | `return;` | Exits `ask_text` early. |
| 13 | `}` | Ends the `if` block. |
| 14 | `int len = strlen(answer);` | Gets the character length of the input string. |
| 15 | `if (len > 0 && answer[len - 1] == '\n') {` | Checks if the last character is the Enter newline `'\n'`. |
| 16 | `answer[len - 1] = '\0';` | Replaces `'\n'` with string terminator `'\0'` so the newline is removed. |
| 17 | `}` | Ends the `if` block. |
| 18 | `}` | Ends `ask_text`. |
| 19 | *(blank)* | Visual spacing. |
| 20 | `int ask_number(char *prompt) {` | Defines `ask_number` to read an integer safely using `fgets` + `atoi`. |
| 21 | `char text[32];` | Temporary character array to hold typed digits. |
| 22 | `printf("%s", prompt);` | Prints the prompt. |
| 23 | `if (fgets(text, 32, stdin) == NULL) {` | Reads a line from `stdin`; returns `0` if input stream ended (EOF). |
| 24 | `return 0;` | Returns `0` so the menu exits cleanly if input ends. |
| 25 | `}` | Ends the `if` block. |
| 26 | `if (text[0] == '\n') {` | Checks if the user just pressed Enter without typing a number. |
| 27 | `return -1;` | Returns `-1` so an accidental Enter doesn't count as `0` (Exit). |
| 28 | `}` | Ends the `if` block. |
| 29 | `return atoi(text);` | Converts the typed digits (e.g. `"5"`) into integer `5` and returns it. |
| 30 | `}` | Ends `ask_number`. |
| 31 | *(blank)* | Visual spacing. |
| 32 | `void get_time_str(char *time_text) {` | Defines `get_time_str` to store the current date and time into `time_text`. |
| 33 | `time_t now = time(NULL);` | Reads current system time (seconds since Jan 1, 1970) using `<time.h>`. |
| 34 | `char *t = ctime(&now);` | Converts `now` into a readable string like `"Sat Nov 28 00:19:20 2026\n"`. |
| 35 | `if (t != NULL) {` | Ensures `ctime` returned a valid string pointer. |
| 36 | `strcpy(time_text, t);` | Copies the formatted time string into `time_text`. |
| 37 | `int len = strlen(time_text);` | Measures length of `time_text`. |
| 38 | `if (len > 0 && time_text[len - 1] == '\n') {` | Checks if `ctime` appended a trailing `'\n'`. |
| 39 | `time_text[len - 1] = '\0';` | Strips that trailing `'\n'`. |
| 40 | `}` | Ends the inner `if` block. |
| 41 | `} else {` | Fallback branch if `ctime` failed. |
| 42 | `strcpy(time_text, "unknown");` | Stores `"unknown"` as the timestamp. |
| 43 | `}` | Ends the `if-else` block. |
| 44 | `}` | Ends `get_time_str`. |
| 45 | *(blank)* | Visual spacing. |
| 46 | `int read_file_text(char *filename, char *text) {` | Reads a source/text file from disk into `text` (returns `0` on success, `-1` if missing). |
| 47 | `FILE *fp = fopen(filename, "r");` | Opens `filename` in text read mode (`"r"`). |
| 48 | `if (fp == NULL) return -1;` | If the file does not exist or cannot be opened, returns `-1`. |
| 49 | *(blank)* | Visual spacing. |
| 50 | `char line[256];` | Holds one line read from the file at a time. |
| 51 | `text[0] = '\0';` | Starts `text` as an empty string before appending lines. |
| 52 | `while (fgets(line, 256, fp) != NULL) {` | Loops through every line of the file until end-of-file (`NULL`). |
| 53 | `if ((int)(strlen(text) + strlen(line)) < 3999) {` | Prevents exceeding the `char content[4000]` buffer limit. |
| 54 | `strcat(text, line);` | Appends the current `line` onto the end of `text`. |
| 55 | `}` | Ends the `if` block. |
| 56 | `}` | Ends the `while` loop. |
| 57 | `fclose(fp);` | Closes the opened file. |
| 58 | `return 0;` | Returns `0` indicating success. |
| 59 | `}` | Ends `read_file_text`. |
| 60 | *(blank)* | Visual spacing. |

### Saved Author & Last Filename in `user.bin` (Lines 61–127)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 61–63 | `/* === Saved Author & Last File (user.bin) === */` | Section banner comment. |
| 64 | *(blank)* | Visual spacing. |
| 65 | `void load_config(struct UserConfig *cfg) {` | Loads `UserConfig` from `user.bin` into `*cfg`. |
| 66 | `cfg->author[0] = '\0';` | Initializes `author` to empty string using `->` pointer operator. |
| 67 | `cfg->last_file[0] = '\0';` | Initializes `last_file` to empty string. |
| 68 | `FILE *fp = fopen(USER_FILE, "rb");` | Opens `user.bin` in binary read mode (`"rb"`). |
| 69 | `if (fp != NULL) {` | Checks if `user.bin` already exists. |
| 70 | `fread(cfg, sizeof(struct UserConfig), 1, fp);` | Reads 1 `UserConfig` struct directly from `user.bin` into `cfg`. |
| 71 | `fclose(fp);` | Closes `user.bin`. |
| 72 | `}` | Ends the `if` block. |
| 73 | `}` | Ends `load_config`. |
| 74 | *(blank)* | Visual spacing. |
| 75 | `void save_config(struct UserConfig *cfg) {` | Writes `UserConfig` to `user.bin`. |
| 76 | `FILE *fp = fopen(USER_FILE, "wb");` | Opens/creates `user.bin` in binary write mode (`"wb"`). |
| 77 | `if (fp != NULL) {` | Checks that opening `user.bin` succeeded. |
| 78 | `fwrite(cfg, sizeof(struct UserConfig), 1, fp);` | Writes 1 `UserConfig` struct to disk in binary. |
| 79 | `fclose(fp);` | Closes `user.bin`. |
| 80 | `}` | Ends the `if` block. |
| 81 | `}` | Ends `save_config`. |
| 82 | *(blank)* | Visual spacing. |
| 83 | `void set_author(char *name) {` | Updates the saved author name without losing `last_file`. |
| 84 | `struct UserConfig cfg;` | Declares a `UserConfig` structure variable. |
| 85 | `load_config(&cfg);` | Loads existing config (or empty defaults) by passing `&cfg`. |
| 86 | `strcpy(cfg.author, name);` | Copies `name` into `cfg.author`. |
| 87 | `save_config(&cfg);` | Saves updated `cfg` back to `user.bin`. |
| 88 | `printf("Author set to: %s\n", cfg.author);` | Prints confirmation message. |
| 89 | `}` | Ends `set_author`. |
| 90 | *(blank)* | Visual spacing. |
| 91 | `void get_saved_author(char *author) {` | Gets the saved author, or asks once if none is saved yet. |
| 92 | `struct UserConfig cfg;` | Declares config struct. |
| 93 | `load_config(&cfg);` | Reads `user.bin`. |
| 94 | `if (cfg.author[0] != '\0') {` | Checks if an author name is already stored. |
| 95 | `strcpy(author, cfg.author);` | Copies saved author into `author`. |
| 96 | `return;` | Returns immediately without prompting the user again. |
| 97 | `}` | Ends the `if` block. |
| 98 | `ask_text("Enter your author name (saved once): ", author, 50);` | Prompts the user once since no author was saved yet. |
| 99 | `if (author[0] == '\0') strcpy(author, "User");` | Uses `"User"` if the user pressed Enter without typing a name. |
| 100 | `strcpy(cfg.author, author);` | Stores the name in `cfg.author`. |
| 101 | `save_config(&cfg);` | Persists it into `user.bin` for future runs. |
| 102 | `}` | Ends `get_saved_author`. |
| 103 | *(blank)* | Visual spacing. |
| 104 | `void get_last_file(char *filename) {` | Copies the last committed/diffed filename into `filename`. |
| 105 | `struct UserConfig cfg;` | Declares config struct. |
| 106 | `load_config(&cfg);` | Loads `user.bin`. |
| 107 | `strcpy(filename, cfg.last_file);` | Copies `cfg.last_file` into `filename`. |
| 108 | `}` | Ends `get_last_file`. |
| 109 | *(blank)* | Visual spacing. |
| 110 | `void pick_filename(char *input, char *out_name) {` | Resolves which filename to use (`input`, or saved `last_file`, or asks user) and saves it. |
| 111 | `struct UserConfig cfg;` | Declares config struct. |
| 112 | `load_config(&cfg);` | Reads `user.bin`. |
| 113 | *(blank)* | Visual spacing. |
| 114 | `if (input != NULL && input[0] != '\0') {` | If the caller passed a non-empty filename (`input`), use it. |
| 115 | `strcpy(out_name, input);` | Copies `input` into `out_name`. |
| 116 | `} else if (cfg.last_file[0] != '\0') {` | Otherwise, if `user.bin` already remembers a file, reuse it. |
| 117 | `strcpy(out_name, cfg.last_file);` | Copies `cfg.last_file` into `out_name`. |
| 118 | `} else {` | If neither exists yet, ask the user. |
| 119 | `ask_text("Filename: ", out_name, 50);` | Prompts for a filename. |
| 120 | `}` | Ends `if-else`. |
| 121 | *(blank)* | Visual spacing. |
| 122 | `if (out_name[0] != '\0') {` | If we ended up with a non-empty filename: |
| 123 | `strcpy(cfg.last_file, out_name);` | Updates `cfg.last_file` to remember it for next time. |
| 124 | `save_config(&cfg);` | Saves `cfg` to `user.bin`. |
| 125 | `}` | Ends the `if` block. |
| 126 | `}` | Ends `pick_filename`. |
| 127 | *(blank)* | Visual spacing. |

### Line-by-Line Diff Algorithm (Lines 128–188)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 128–130 | `/* === Line-by-Line Diff === */` | Section banner comment. |
| 131 | *(blank)* | Visual spacing. |
| 132 | `int split_lines(char *text, char lines[][200], int max_lines) {` | Splits a multiline `text` string into a 2D array `lines` and returns line count. |
| 133 | `int count = 0;` | Counts how many lines have been extracted. |
| 134 | `int i = 0;` | Index walking through `text` character by character. |
| 135 | `while (text[i] != '\0' && count < max_lines) {` | Loops until end of string or `max_lines` reached. |
| 136 | `int j = 0;` | Column index within the current line `lines[count]`. |
| 137 | `while (text[i] != '\0' && text[i] != '\n') {` | Reads characters of one line until `'\n'` or `'\0'`. |
| 138 | `if (text[i] != '\r' && j < 199) {` | Ignores `'\r'` and keeps line length within 199 chars. |
| 139 | `lines[count][j++] = text[i];` | Stores character in `lines[count][j]` and increments `j`. |
| 140 | `}` | Ends the `if` block. |
| 141 | `i++;` | Advances to next character in `text`. |
| 142 | `}` | Ends inner `while` loop for one line. |
| 143 | `lines[count][j] = '\0';` | Null-terminates the extracted line string. |
| 144 | `count++;` | Increments total line count. |
| 145 | `if (text[i] == '\n') i++;` | Skips over the newline `'\n'` so the next iteration starts the next line. |
| 146 | `}` | Ends outer `while` loop. |
| 147 | `return count;` | Returns total number of lines stored in `lines`. |
| 148 | `}` | Ends `split_lines`. |
| 149 | *(blank)* | Visual spacing. |
| 150 | `void count_line_changes(char *old_text, char *new_text, int *added, int *deleted) {` | Compares lines of `old_text` vs `new_text` and writes counts to `*added` and `*deleted`. |
| 151 | `char old_lines[100][200];` | 2D array holding up to 100 lines of `old_text` (each up to 199 chars). |
| 152 | `char new_lines[100][200];` | 2D array holding up to 100 lines of `new_text`. |
| 153 | `int n1 = split_lines(old_text, old_lines, 100);` | Splits `old_text` into `old_lines`; `n1` = old line count. |
| 154 | `int n2 = split_lines(new_text, new_lines, 100);` | Splits `new_text` into `new_lines`; `n2` = new line count. |
| 155 | *(blank)* | Visual spacing. |
| 156 | `int used[100] = {0};` | Tracks which lines in `new_lines` have already been matched (`0` = unmatched, `1` = matched). |
| 157 | `int matched = 0;` | Total number of unchanged lines found in both texts. |
| 158 | `for (int i = 0; i < n1; i++) {` | Loops over every line in `old_lines`. |
| 159 | `for (int j = 0; j < n2; j++) {` | Searches through lines in `new_lines`. |
| 160 | `if (used[j] == 0 && strcmp(old_lines[i], new_lines[j]) == 0) {` | If new line `j` isn't matched yet and equals old line `i`: |
| 161 | `used[j] = 1;` | Marks new line `j` as matched so it can't match twice. |
| 162 | `matched++;` | Increments matched-line count. |
| 163 | `break;` | Stops searching `new_lines` for this old line `i`. |
| 164 | `}` | Ends the `if` block. |
| 165 | `}` | Ends inner `for` loop. |
| 166 | `}` | Ends outer `for` loop. |
| 167 | *(blank)* | Visual spacing. |
| 168 | `*deleted = n1 - matched;` | Old lines that had no match in new text = deleted (or replaced) lines. |
| 169 | `*added = n2 - matched;` | New lines that had no match in old text = added (or replacement) lines. |
| 170 | `}` | Ends `count_line_changes`. |
| 171 | *(blank)* | Visual spacing. |
| 172 | `int find_last_commit(char *filename, char *old_text) {` | Finds the newest saved `content` for `filename` in `commits.bin` and returns total commit count. |
| 173 | `old_text[0] = '\0';` | Defaults `old_text` to empty (used if this is the file's first commit). |
| 174 | `int count = 0;` | Counts total commits stored in `commits.bin`. |
| 175 | `FILE *fp = fopen(COMMITS_FILE, "rb");` | Opens `commits.bin` in binary read mode (`"rb"`). |
| 176 | `if (fp != NULL) {` | Proceeds only if `commits.bin` exists. |
| 177 | `struct Commit c;` | Temporary variable to read each commit record into. |
| 178 | `while (fread(&c, sizeof(struct Commit), 1, fp) == 1) {` | Reads one `struct Commit` at a time until end of file. |
| 179 | `count++;` | Counts every commit read. |
| 180 | `if (strcmp(c.filename, filename) == 0) {` | Checks if this commit belongs to `filename`. |
| 181 | `strcpy(old_text, c.content);` | Overwrites `old_text` so by loop end it holds the latest committed content for `filename`. |
| 182 | `}` | Ends the `if` block. |
| 183 | `}` | Ends the `while` loop. |
| 184 | `fclose(fp);` | Closes `commits.bin`. |
| 185 | `}` | Ends the outer `if` block. |
| 186 | `return count;` | Returns total number of commits in `commits.bin`. |
| 187 | `}` | Ends `find_last_commit`. |
| 188 | *(blank)* | Visual spacing. |

### Display Helpers & Version Control Commands (Lines 189–298)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 189–191 | `/* === Display & Version Control Commands === */` | Section banner comment. |
| 192 | *(blank)* | Visual spacing. |
| 193 | `void show_commit(struct Commit *c) {` | Displays one commit using a `struct Commit *` pointer. |
| 194 | `printf("#%d \| Author: %s \| File: %s \| +%d / -%d lines \| %s\n",` | First line of formatted commit output. |
| 195 | `c->id, c->author, c->filename, c->lines_added, c->lines_deleted, c->timestamp);` | Accesses struct members via `->`. |
| 196 | `printf("   Message: %s", c->message);` | Prints the commit message. |
| 197 | `if (c->task_id > 0) printf(" (Task #%d)", c->task_id);` | Prints linked task ID if non-zero. |
| 198 | `printf("\n");` | Finishes the line. |
| 199 | `}` | Ends `show_commit`. |
| 200 | *(blank)* | Visual spacing. |
| 201 | `void show_task(struct Task *t) {` | Displays one task using a `struct Task *` pointer. |
| 202 | `printf("#%d [%s] Owner: %s", t->id, t->status, t->author);` | Prints task ID, status (`OPEN`/`DONE`), and owner via `->`. |
| 203 | `if (t->commit_id > 0) printf(" \| Commit #%d", t->commit_id);` | Prints linked commit ID if linked. |
| 204 | `printf(" - %s\n", t->title);` | Prints task title and newline. |
| 205 | `}` | Ends `show_task`. |
| 206 | *(blank)* | Visual spacing. |
| 207 | `void commit_file(char *filename, char *message, int task_id) {` | Saves a new commit snapshot into `commits.bin` and links `task_id` if provided. |
| 208 | `char target[50];` | Holds resolved filename. |
| 209 | `pick_filename(filename, target);` | Picks `filename`, remembered `last_file`, or prompts user, and saves it. |
| 210 | *(blank)* | Visual spacing. |
| 211 | `char new_text[4000];` | Buffer for the file's current text on disk. |
| 212 | `if (read_file_text(target, new_text) < 0) {` | Reads `target`; if missing: |
| 213 | `printf("Error: File '%s' not found.\n", target);` | Prints error message. |
| 214 | `return;` | Aborts commit. |
| 215 | `}` | Ends the `if` block. |
| 216 | *(blank)* | Visual spacing. |
| 217 | `char author[50];` | Holds author name. |
| 218 | `get_saved_author(author);` | Loads author from `user.bin` (asks only once if unset). |
| 219 | *(blank)* | Visual spacing. |
| 220 | `char old_text[4000];` | Holds previous committed text of `target`. |
| 221 | `int total = find_last_commit(target, old_text);` | Loads `old_text` and gets current number of commits in `commits.bin`. |
| 222 | *(blank)* | Visual spacing. |
| 223 | `if (new_text[0] == '\0') {` | Checks if the file on disk is completely empty (`0` bytes). |
| 224 | `printf("Warning: '%s' is empty on disk (make sure to save the file first!).\n", target);` | Reminds the user to save the file in their editor before committing. |
| 225 | `} else if (strcmp(old_text, new_text) == 0) {` | Otherwise checks if disk contents match the last commit verbatim. |
| 226 | `printf("Note: '%s' has no changes since the last commit (did you save your edits?).\n", target);` | Warns why diff will be `+0 / -0`. |
| 227 | `}` | Ends the `if-else` warning block. |
| 228 | *(blank)* | Visual spacing. |
| 229 | `struct Commit c;` | Declares new `Commit` record to write. |
| 230 | `c.id = total + 1;` | Assigns next sequential commit ID. |
| 231 | `strcpy(c.author, author);` | Sets commit author. |
| 232 | `strcpy(c.filename, target);` | Sets committed filename. |
| 233 | `strcpy(c.message, message);` | Sets commit message. |
| 234 | `c.task_id = (task_id > 0) ? task_id : 0;` | Uses `task_id` if positive, otherwise `0`. |
| 235 | `get_time_str(c.timestamp);` | Records current timestamp via `<time.h>`. |
| 236 | `strcpy(c.content, new_text);` | Stores current file text inside the commit struct. |
| 237 | `count_line_changes(old_text, new_text, &c.lines_added, &c.lines_deleted);` | Computes `lines_added` and `lines_deleted` via pointers. |
| 238 | *(blank)* | Visual spacing. |
| 239 | `FILE *fp = fopen(COMMITS_FILE, "ab");` | Opens `commits.bin` in binary append mode (`"ab"`). |
| 240 | `if (fp == NULL) return;` | Safety check if file open failed. |
| 241 | `fwrite(&c, sizeof(struct Commit), 1, fp);` | Appends the `struct Commit` record to `commits.bin`. |
| 242 | `fclose(fp);` | Closes `commits.bin`. |
| 243 | *(blank)* | Visual spacing. |
| 244 | `if (c.task_id > 0) {` | If a task ID was linked: |
| 245 | `struct Task list[100];` | Array of structures to load existing tasks (up to 100). |
| 246 | `int n = 0;` | Number of tasks loaded. |
| 247 | `FILE *tfp = fopen(TASKS_FILE, "rb");` | Opens `tasks.bin` to read existing tasks. |
| 248 | `if (tfp != NULL) {` | Proceeds if `tasks.bin` exists. |
| 249 | `while (n < 100 && fread(&list[n], sizeof(struct Task), 1, tfp) == 1) {` | Reads each task into `list[n]`. |
| 250 | `if (list[n].id == c.task_id) list[n].commit_id = c.id;` | Links matching task's `commit_id` to this commit. |
| 251 | `n++;` | Increments task count. |
| 252 | `}` | Ends `while` loop. |
| 253 | `fclose(tfp);` | Closes `tasks.bin` after reading. |
| 254 | `tfp = fopen(TASKS_FILE, "wb");` | Re-opens `tasks.bin` in `"wb"` mode to overwrite with updated array. |
| 255 | `if (tfp != NULL) {` | Checks open succeeded. |
| 256 | `fwrite(list, sizeof(struct Task), n, tfp);` | Writes all `n` task structs back to `tasks.bin`. |
| 257 | `fclose(tfp);` | Closes `tasks.bin`. |
| 258 | `}` | Ends write `if` block. |
| 259 | `}` | Ends read `if` block. |
| 260 | `}` | Ends `if (c.task_id > 0)`. |
| 261 | *(blank)* | Visual spacing. |
| 262 | `show_commit(&c);` | Prints the saved commit details using `&c`. |
| 263 | `}` | Ends `commit_file`. |
| 264 | *(blank)* | Visual spacing. |
| 265 | `void view_commits(char *filter_author) {` | Prints all commits (`NULL`) or only commits by `filter_author`. |
| 266 | `FILE *fp = fopen(COMMITS_FILE, "rb");` | Opens `commits.bin` for reading. |
| 267 | `if (fp == NULL) {` | If `commits.bin` doesn't exist yet: |
| 268 | `printf("No commits yet.\n");` | Tells user there are no commits. |
| 269 | `return;` | Exits function. |
| 270 | `}` | Ends the `if` block. |
| 271 | *(blank)* | Visual spacing. |
| 272 | `struct Commit c;` | Holds one commit read from file. |
| 273 | `int found = 0;` | Counts how many matching commits were printed. |
| 274 | `printf("\n=== Commits ===\n");` | Prints section header. |
| 275 | `while (fread(&c, sizeof(struct Commit), 1, fp) == 1) {` | Loops through every commit in `commits.bin`. |
| 276 | `if (filter_author == NULL \|\| filter_author[0] == '\0' \|\|` | Shows commit if no author filter was given, OR... |
| 277 | `strcmp(c.author, filter_author) == 0) {` | ...if `c.author` exactly matches `filter_author`. |
| 278 | `show_commit(&c);` | Prints the commit. |
| 279 | `found++;` | Increments displayed count. |
| 280 | `}` | Ends the `if` block. |
| 281 | `}` | Ends the `while` loop. |
| 282 | `if (found == 0) printf("No matching commits.\n");` | Prints message if nothing matched. |
| 283 | `printf("\n");` | Trailing blank line. |
| 284 | `fclose(fp);` | Closes `commits.bin`. |
| 285 | `}` | Ends `view_commits`. |
| 286 | *(blank)* | Visual spacing. |
| 287 | `void check_diff(char *filename) {` | Computes and prints line additions/deletions vs last commit of a file. |
| 288 | `char target[50];` | Holds resolved filename. |
| 289 | `pick_filename(filename, target);` | Picks `filename`, saved `last_file`, or asks user. |
| 290 | *(blank)* | Visual spacing. |
| 291 | `char new_text[4000];` | Holds current file contents on disk. |
| 292 | `if (read_file_text(target, new_text) < 0) {` | Reads working file; if missing: |
| 293 | `printf("Error: File '%s' not found.\n", target);` | Prints error message. |
| 294 | `return;` | Exits function. |
| 295 | `}` | Ends the `if` block. |
| 296 | *(blank)* | Visual spacing. |
| 297 | `char old_text[4000];` | Holds last committed file text. |
| 298 | `find_last_commit(target, old_text);` | Loads previous committed version from `commits.bin` (or `""` if none). |
| 299 | *(blank)* | Visual spacing. |
| 300 | `int added = 0, deleted = 0;` | Variables to receive added and deleted line counts. |
| 301 | `count_line_changes(old_text, new_text, &added, &deleted);` | Calculates line diff into `added` and `deleted`. |
| 302 | `printf("Diff for '%s': Lines added = %d, Lines deleted = %d\n", target, added, deleted);` | Prints the diff summary. |
| 303 | `}` | Ends `check_diff`. |
| 304 | *(blank)* | Visual spacing. |

### Tasks (`tasks.bin`) (Lines 305–384)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 305–307 | `/* === Tasks (tasks.bin) - Add, View, Mark Done === */` | Section banner comment. |
| 308 | *(blank)* | Visual spacing. |
| 309 | `void add_task(char *title) {` | Adds a new task with status `"OPEN"` to `tasks.bin`. |
| 310 | `char author[50];` | Holds author name. |
| 311 | `get_saved_author(author);` | Uses saved author from `user.bin` (or asks once). |
| 312 | *(blank)* | Visual spacing. |
| 313 | `int count = 0;` | Counts existing tasks to compute next task ID. |
| 314 | `FILE *rfp = fopen(TASKS_FILE, "rb");` | Opens `tasks.bin` for reading. |
| 315 | `if (rfp != NULL) {` | If `tasks.bin` exists: |
| 316 | `struct Task temp;` | Temporary variable for reading records. |
| 317 | `while (fread(&temp, sizeof(struct Task), 1, rfp) == 1) count++;` | Counts every existing `Task` struct. |
| 318 | `fclose(rfp);` | Closes `tasks.bin`. |
| 319 | `}` | Ends the `if` block. |
| 320 | *(blank)* | Visual spacing. |
| 321 | `struct Task t;` | Declares new `Task` struct. |
| 322 | `t.id = count + 1;` | Assigns next sequential ID. |
| 323 | `strcpy(t.title, title);` | Sets task title. |
| 324 | `strcpy(t.author, author);` | Sets task owner. |
| 325 | `strcpy(t.status, "OPEN");` | Sets initial status to `"OPEN"`. |
| 326 | `t.commit_id = 0;` | No linked commit yet (`0`). |
| 327 | *(blank)* | Visual spacing. |
| 328 | `FILE *wfp = fopen(TASKS_FILE, "ab");` | Opens `tasks.bin` in append binary mode (`"ab"`). |
| 329 | `if (wfp == NULL) return;` | Exits if file couldn't be opened. |
| 330 | `fwrite(&t, sizeof(struct Task), 1, wfp);` | Writes the new `Task` struct to `tasks.bin`. |
| 331 | `fclose(wfp);` | Closes `tasks.bin`. |
| 332 | *(blank)* | Visual spacing. |
| 333 | `show_task(&t);` | Prints the created task. |
| 334 | `}` | Ends `add_task`. |
| 335 | *(blank)* | Visual spacing. |
| 336 | `void mark_task_done(int task_id) {` | Finds task `task_id` and marks its status `"DONE"`. |
| 337 | `struct Task list[100];` | Array of structures to load all tasks for editing. |
| 338 | `int n = 0, found = 0;` | `n` = tasks loaded, `found` = whether `task_id` matched. |
| 339 | *(blank)* | Visual spacing. |
| 340 | `FILE *rfp = fopen(TASKS_FILE, "rb");` | Opens `tasks.bin` for reading. |
| 341 | `if (rfp == NULL) {` | If `tasks.bin` does not exist yet: |
| 342 | `printf("No tasks yet.\n");` | Prints message. |
| 343 | `return;` | Exits function. |
| 344 | `}` | Ends the `if` block. |
| 345 | `while (n < 100 && fread(&list[n], sizeof(struct Task), 1, rfp) == 1) {` | Reads every task into `list[n]`. |
| 346 | `if (list[n].id == task_id) {` | Checks if this task matches `task_id`. |
| 347 | `strcpy(list[n].status, "DONE");` | Changes status to `"DONE"`. |
| 348 | `found = 1;` | Marks that we found the task. |
| 349 | `}` | Ends the `if` block. |
| 350 | `n++;` | Increments total count `n`. |
| 351 | `}` | Ends the `while` loop. |
| 352 | `fclose(rfp);` | Closes `tasks.bin`. |
| 353 | *(blank)* | Visual spacing. |
| 354 | `if (found == 0) {` | If `task_id` was not in `tasks.bin`: |
| 355 | `printf("Error: Task #%d not found.\n", task_id);` | Prints error. |
| 356 | `return;` | Exits without rewriting file. |
| 357 | `}` | Ends the `if` block. |
| 358 | *(blank)* | Visual spacing. |
| 359 | `FILE *wfp = fopen(TASKS_FILE, "wb");` | Opens `tasks.bin` in `"wb"` mode to save updated tasks. |
| 360 | `if (wfp != NULL) {` | Checks open succeeded. |
| 361 | `fwrite(list, sizeof(struct Task), n, wfp);` | Writes all `n` tasks back to `tasks.bin`. |
| 362 | `fclose(wfp);` | Closes `tasks.bin`. |
| 363 | `}` | Ends the `if` block. |
| 364 | `printf("Task #%d marked DONE.\n", task_id);` | Prints confirmation. |
| 365 | `}` | Ends `mark_task_done`. |
| 366 | *(blank)* | Visual spacing. |
| 367 | `void view_tasks(void) {` | Displays all tasks stored in `tasks.bin`. |
| 368 | `FILE *fp = fopen(TASKS_FILE, "rb");` | Opens `tasks.bin` for reading. |
| 369 | `if (fp == NULL) {` | If file does not exist yet: |
| 370 | `printf("No tasks yet.\n");` | Prints message. |
| 371 | `return;` | Exits function. |
| 372 | `}` | Ends the `if` block. |
| 373 | *(blank)* | Visual spacing. |
| 374 | `struct Task t;` | Holds one task record per iteration. |
| 375 | `int count = 0;` | Counts printed tasks. |
| 376 | `printf("\n=== Tasks ===\n");` | Prints section header. |
| 377 | `while (fread(&t, sizeof(struct Task), 1, fp) == 1) {` | Reads one `Task` at a time. |
| 378 | `show_task(&t);` | Prints task using pointer `&t`. |
| 379 | `count++;` | Increments task count. |
| 380 | `}` | Ends the `while` loop. |
| 381 | `if (count == 0) printf("No tasks yet.\n");` | Prints message if file was empty. |
| 382 | `printf("\n");` | Trailing blank line. |
| 383 | `fclose(fp);` | Closes `tasks.bin`. |
| 384 | `}` | Ends `view_tasks`. |

---

## 3. `main.c` (Lines 1–134)

### Includes & Help Output (Lines 1–19)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 1 | `#include "functions.h"` | Includes our structs and function prototypes from `functions.h`. |
| 2 | *(blank)* | Visual spacing. |
| 3 | `#include <stdio.h>` | Standard I/O (`printf`). |
| 4 | `#include <stdlib.h>` | Standard library (`atoi` for converting CLI numeric arguments). |
| 5 | `#include <string.h>` | String comparison (`strcmp`). |
| 6 | *(blank)* | Visual spacing. |
| 7 | `void print_help(char *prog) {` | Prints all supported terminal commands using the program name `prog`. |
| 8 | `printf("MiniGit - Simple Code & Version Management\n\n");` | Prints tool heading. |
| 9 | `printf("Commands:\n");` | Prints section label. |
| 10 | `printf("  %s user <name>                Set author name once\n", prog);` | Shows `user` command usage. |
| 11 | `printf("  %s commit <file> \"<msg>\" [id] Save commit (uses saved author)\n", prog);` | Shows `commit` command usage. |
| 12 | `printf("  %s log                        Show all commits\n", prog);` | Shows `log` command usage. |
| 13 | `printf("  %s who [author]               Check who committed what\n", prog);` | Shows `who` command usage. |
| 14 | `printf("  %s diff [file]                Count lines added & deleted\n", prog);` | Shows `diff` command usage. |
| 15 | `printf("  %s task add \"<title>\"         Add a task\n", prog);` | Shows `task add` usage. |
| 16 | `printf("  %s task list                  View all tasks\n", prog);` | Shows `task list` usage. |
| 17 | `printf("  %s task done <task_id>        Mark task DONE\n\n", prog);` | Shows `task done` usage. |
| 18 | `}` | Ends `print_help`. |
| 19 | *(blank)* | Visual spacing. |

### Interactive Menu `run_menu` (Lines 20–85)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 20 | `void run_menu(void) {` | Runs the interactive numbered menu when `./mygit` is launched with no arguments. |
| 21 | `char file[50], last[50], msg[100], name[50];` | Buffers for filename, remembered filename, message/title, and author name. |
| 22 | `int choice, tid;` | Stores menu selection (`choice`) and task ID (`tid`). |
| 23 | *(blank)* | Visual spacing. |
| 24 | `while (1) {` | Infinite loop repeating the menu until the user picks `0`. |
| 25 | `get_last_file(last);` | Reads the last used filename from `user.bin` into `last`. |
| 26 | `printf("\n=== MiniGit Menu ===\n");` | Prints menu banner. |
| 27 | `printf("1. Commit a file\n");` | Menu option 1. |
| 28 | `printf("2. View all commits (log)\n");` | Menu option 2. |
| 29 | `printf("3. Check who committed what (who)\n");` | Menu option 3. |
| 30 | `printf("4. Check line diff (diff)\n");` | Menu option 4. |
| 31 | `printf("5. Add task\n");` | Menu option 5. |
| 32 | `printf("6. View tasks\n");` | Menu option 6. |
| 33 | `printf("7. Mark task DONE\n");` | Menu option 7. |
| 34 | `printf("8. Set / change author name\n");` | Menu option 8. |
| 35 | `printf("0. Exit\n");` | Menu option 0. |
| 36 | *(blank)* | Visual spacing. |
| 37 | `choice = ask_number("Enter choice: ");` | Prompts for menu choice number. |
| 38 | `if (choice == 0) {` | Checks if user chose `0` (or EOF returned `0`). |
| 39 | `printf("Goodbye!\n");` | Prints exit message. |
| 40 | `break;` | Exits the `while (1)` loop. |
| 41 | `}` | Ends the `if` block. |
| 42 | *(blank)* | Visual spacing. |
| 43 | `switch (choice) {` | Dispatches based on `choice`. |
| 44 | `case 1:` | Commit a file: |
| 45 | `if (last[0] != '\0') printf("File (Enter for %s): ", last);` | Shows saved filename hint if one exists. |
| 46 | `else printf("Filename: ");` | Otherwise asks normally for filename. |
| 47 | `ask_text("", file, 50);` | Reads filename (or empty string if Enter pressed). |
| 48 | `ask_text("Commit message: ", msg, 100);` | Reads commit message. |
| 49 | `tid = ask_number("Task ID (0 if none): ");` | Reads optional linked task ID. |
| 50 | `commit_file(file, msg, tid);` | Runs commit logic. |
| 51 | `break;` | Ends `case 1`. |
| 52 | `case 2:` | View all commits: |
| 53 | `view_commits(NULL);` | Calls `view_commits` with `NULL` (no author filter). |
| 54 | `break;` | Ends `case 2`. |
| 55 | `case 3:` | Check who committed what: |
| 56 | `ask_text("Author name (blank for all): ", name, 50);` | Reads optional author name. |
| 57 | `view_commits(name);` | Displays matching commits. |
| 58 | `break;` | Ends `case 3`. |
| 59 | `case 4:` | Check line diff: |
| 60 | `if (last[0] != '\0') printf("File (Enter for %s): ", last);` | Shows saved filename hint if available. |
| 61 | `else printf("Filename: ");` | Otherwise asks normally. |
| 62 | `ask_text("", file, 50);` | Reads filename (blank reuses `last`). |
| 63 | `check_diff(file);` | Computes and prints lines added/deleted. |
| 64 | `break;` | Ends `case 4`. |
| 65 | `case 5:` | Add task: |
| 66 | `ask_text("Task title: ", msg, 100);` | Reads task title. |
| 67 | `add_task(msg);` | Saves task to `tasks.bin`. |
| 68 | `break;` | Ends `case 5`. |
| 69 | `case 6:` | View tasks: |
| 70 | `view_tasks();` | Displays all tasks from `tasks.bin`. |
| 71 | `break;` | Ends `case 6`. |
| 72 | `case 7:` | Mark task DONE: |
| 73 | `tid = ask_number("Task ID: ");` | Reads task ID. |
| 74 | `mark_task_done(tid);` | Updates task status to `"DONE"`. |
| 75 | `break;` | Ends `case 7`. |
| 76 | `case 8:` | Change author name: |
| 77 | `ask_text("New author name: ", name, 50);` | Reads new author name. |
| 78 | `set_author(name);` | Saves new author in `user.bin`. |
| 79 | `break;` | Ends `case 8`. |
| 80 | `default:` | Handles any number outside `0`–`8`. |
| 81 | `printf("Invalid choice.\n");` | Prints error message. |
| 82 | `}` | Ends `switch`. |
| 83 | `}` | Ends `while (1)`. |
| 84 | `}` | Ends `run_menu`. |
| 85 | *(blank)* | Visual spacing. |

### `main` CLI Entry Point (Lines 86–134)
| Line | Code | Explanation |
| :--- | :--- | :--- |
| 86 | `int main(int argc, char *argv[]) {` | Program entry point receiving `argc` (argument count) and `argv` (argument strings). |
| 87 | `if (argc < 2) {` | If only `./mygit` was typed (no subcommand): |
| 88 | `run_menu();` | Launches the interactive menu. |
| 89 | `return 0;` | Exits program with status `0` (success). |
| 90 | `}` | Ends the `if` block. |
| 91 | *(blank)* | Visual spacing. |
| 92 | `if (strcmp(argv[1], "help") == 0 \|\| strcmp(argv[1], "--help") == 0) {` | Checks if first command word is `help` or `--help`. |
| 93 | `print_help(argv[0]);` | Prints help instructions (`argv[0]` is executable name). |
| 94 | `return 0;` | Exits cleanly. |
| 95 | `}` | Ends the `if` block. |
| 96 | `if (strcmp(argv[1], "user") == 0 && argc >= 3) {` | Matches `./mygit user <name>`. |
| 97 | `set_author(argv[2]);` | Saves `argv[2]` as the author in `user.bin`. |
| 98 | `return 0;` | Exits cleanly. |
| 99 | `}` | Ends the `if` block. |
| 100 | `if (strcmp(argv[1], "commit") == 0 && argc >= 4) {` | Matches `./mygit commit <file> "<msg>" [id]`. |
| 101 | `int tid = (argc >= 5) ? atoi(argv[4]) : 0;` | Converts optional 4th argument `argv[4]` to task ID, or defaults to `0`. |
| 102 | `commit_file(argv[2], argv[3], tid);` | Commits file `argv[2]` with message `argv[3]`. |
| 103 | `return 0;` | Exits cleanly. |
| 104 | `}` | Ends the `if` block. |
| 105 | `if (strcmp(argv[1], "log") == 0) {` | Matches `./mygit log`. |
| 106 | `view_commits(NULL);` | Prints all commits. |
| 107 | `return 0;` | Exits cleanly. |
| 108 | `}` | Ends the `if` block. |
| 109 | `if (strcmp(argv[1], "who") == 0) {` | Matches `./mygit who` or `./mygit who <author>`. |
| 110 | `view_commits((argc >= 3) ? argv[2] : NULL);` | Filters by `argv[2]` if given, or shows all if omitted. |
| 111 | `return 0;` | Exits cleanly. |
| 112 | `}` | Ends the `if` block. |
| 113 | `if (strcmp(argv[1], "diff") == 0) {` | Matches `./mygit diff` or `./mygit diff <file>`. |
| 114 | `check_diff((argc >= 3) ? argv[2] : NULL);` | Diffs `argv[2]` if given, or reuses remembered `last_file`. |
| 115 | `return 0;` | Exits cleanly. |
| 116 | `}` | Ends the `if` block. |
| 117 | `if (strcmp(argv[1], "task") == 0 && argc >= 3) {` | Matches any `./mygit task ...` command. |
| 118 | `if (strcmp(argv[2], "add") == 0 && argc >= 4) {` | Matches `./mygit task add "<title>"`. |
| 119 | `add_task(argv[3]);` | Creates the task. |
| 120 | `return 0;` | Exits cleanly. |
| 121 | `}` | Ends `task add` block. |
| 122 | `if (strcmp(argv[2], "list") == 0) {` | Matches `./mygit task list`. |
| 123 | `view_tasks();` | Displays all tasks. |
| 124 | `return 0;` | Exits cleanly. |
| 125 | `}` | Ends `task list` block. |
| 126 | `if (strcmp(argv[2], "done") == 0 && argc >= 4) {` | Matches `./mygit task done <task_id>`. |
| 127 | `mark_task_done(atoi(argv[3]));` | Converts `argv[3]` to integer ID and marks task DONE. |
| 128 | `return 0;` | Exits cleanly. |
| 129 | `}` | Ends `task done` block. |
| 130 | `}` | Ends `task` block. |
| 131 | *(blank)* | Visual spacing. |
| 132 | `printf("Unknown command. Run '%s help'.\n", argv[0]);` | Prints fallback error for unrecognized commands. |
| 133 | `return 1;` | Exits with non-zero status `1` (error). |
| 134 | `}` | Ends `main`. |

---

## 4. `Makefile` (Lines 1–19)

| Line | Code | Explanation |
| :--- | :--- | :--- |
| 1 | `CC = gcc` | Sets compiler command to `gcc`. |
| 2 | `CFLAGS = -std=c11 -Wall -Wextra -Wpedantic` | Enables C11 standard and strict compiler warnings. |
| 3 | `SAN_FLAGS = -g -fsanitize=address,undefined` | Debug symbols + memory/undefined-behavior sanitizer flags for `make sanitize`. |
| 4 | *(blank)* | Visual spacing. |
| 5 | `SRCS = main.c functions.c` | Lists both C source files to compile together. |
| 6 | `TARGET = mygit` | Output executable filename. |
| 7 | *(blank)* | Visual spacing. |
| 8 | `.PHONY: all sanitize clean` | Declares `all`, `sanitize`, `clean` as build targets (not filenames). |
| 9 | *(blank)* | Visual spacing. |
| 10 | `all: $(TARGET)` | Default `make` target builds `mygit`. |
| 11 | *(blank)* | Visual spacing. |
| 12 | `$(TARGET): $(SRCS) functions.h` | Rebuilds `mygit` whenever `main.c`, `functions.c`, or `functions.h` changes. |
| 13 | `	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)` | Compiles `main.c` and `functions.c` into `./mygit`. |
| 14 | *(blank)* | Visual spacing. |
| 15 | `sanitize: $(SRCS) functions.h` | Target for `make sanitize` (debugging build). |
| 16 | `	$(CC) $(CFLAGS) $(SAN_FLAGS) $(SRCS) -o $(TARGET)` | Compiles with AddressSanitizer and UndefinedBehaviorSanitizer enabled. |
| 17 | *(blank)* | Visual spacing. |
| 18 | `clean:` | Target for `make clean`. |
| 19 | `	rm -rf $(TARGET) $(TARGET).dSYM *.o` | Removes compiled binary, debug bundle, and object files. |
