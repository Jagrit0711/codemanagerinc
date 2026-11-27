#include "functions.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_help(char *prog) {
    printf("MiniGit - Simple Code & Version Management\n\n");
    printf("Commands:\n");
    printf("  %s user <name>                Set author name once\n", prog);
    printf("  %s commit <file> \"<msg>\" [id] Save commit (uses saved author)\n", prog);
    printf("  %s log                        Show all commits\n", prog);
    printf("  %s who [author]               Check who committed what\n", prog);
    printf("  %s diff [file]                Count lines added & deleted\n", prog);
    printf("  %s task add \"<title>\"         Add a task\n", prog);
    printf("  %s task list                  View all tasks\n", prog);
    printf("  %s task done <task_id>        Mark task DONE\n\n", prog);
}

void run_menu(void) {
    char file[50], last[50], msg[100], name[50];
    int choice, tid;

    while (1) {
        get_last_file(last);
        printf("\n=== MiniGit Menu ===\n");
        printf("1. Commit a file\n");
        printf("2. View all commits (log)\n");
        printf("3. Check who committed what (who)\n");
        printf("4. Check line diff (diff)\n");
        printf("5. Add task\n");
        printf("6. View tasks\n");
        printf("7. Mark task DONE\n");
        printf("8. Set / change author name\n");
        printf("0. Exit\n");

        choice = ask_number("Enter choice: ");
        if (choice == 0) {
            printf("Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                if (last[0] != '\0') printf("File (Enter for %s): ", last);
                else printf("Filename: ");
                ask_text("", file, 50);
                ask_text("Commit message: ", msg, 100);
                tid = ask_number("Task ID (0 if none): ");
                commit_file(file, msg, tid);
                break;
            case 2:
                view_commits(NULL);
                break;
            case 3:
                ask_text("Author name (blank for all): ", name, 50);
                view_commits(name);
                break;
            case 4:
                if (last[0] != '\0') printf("File (Enter for %s): ", last);
                else printf("Filename: ");
                ask_text("", file, 50);
                check_diff(file);
                break;
            case 5:
                ask_text("Task title: ", msg, 100);
                add_task(msg);
                break;
            case 6:
                view_tasks();
                break;
            case 7:
                tid = ask_number("Task ID: ");
                mark_task_done(tid);
                break;
            case 8:
                ask_text("New author name: ", name, 50);
                set_author(name);
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        run_menu();
        return 0;
    }

    if (strcmp(argv[1], "help") == 0 || strcmp(argv[1], "--help") == 0) {
        print_help(argv[0]);
        return 0;
    }
    if (strcmp(argv[1], "user") == 0 && argc >= 3) {
        set_author(argv[2]);
        return 0;
    }
    if (strcmp(argv[1], "commit") == 0 && argc >= 4) {
        int tid = (argc >= 5) ? atoi(argv[4]) : 0;
        commit_file(argv[2], argv[3], tid);
        return 0;
    }
    if (strcmp(argv[1], "log") == 0) {
        view_commits(NULL);
        return 0;
    }
    if (strcmp(argv[1], "who") == 0) {
        view_commits((argc >= 3) ? argv[2] : NULL);
        return 0;
    }
    if (strcmp(argv[1], "diff") == 0) {
        check_diff((argc >= 3) ? argv[2] : NULL);
        return 0;
    }
    if (strcmp(argv[1], "task") == 0 && argc >= 3) {
        if (strcmp(argv[2], "add") == 0 && argc >= 4) {
            add_task(argv[3]);
            return 0;
        }
        if (strcmp(argv[2], "list") == 0) {
            view_tasks();
            return 0;
        }
        if (strcmp(argv[2], "done") == 0 && argc >= 4) {
            mark_task_done(atoi(argv[3]));
            return 0;
        }
    }

    printf("Unknown command. Run '%s help'.\n", argv[0]);
    return 1;
}
