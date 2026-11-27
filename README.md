# MiniGit — Beginner C Version Control & Task Tracker

Built strictly with **PRC 1001** standard C (`stdio.h`, `stdlib.h`, `string.h`, `time.h`), `struct` + `->` pointers, arrays of `struct`s, binary files (`.bin`), and `argc`/`argv`.

## Binary Files
- `user.bin` — Remembers your author name and last used filename
- `commits.bin` — Stores `struct Commit` (`id`, `author`, `filename`, `message`, `lines_added`, `lines_deleted`, `task_id`, `timestamp`, `content`)
- `tasks.bin` — Stores `struct Task` (`id`, `title`, `author`, `status`, `commit_id`)

## Build & Demo
```bash
cd /Users/zylon/Documents/mygit-c
make
mkdir demo && cd demo

../mygit user Alice
../mygit task add "Build login page"
printf 'hello\n' > main.c
../mygit commit main.c "Initial code" 1

printf 'hello meao lol\n' > main.c
../mygit diff
../mygit commit main.c "Updated line"

../mygit who
../mygit task done 1
../mygit task list
```
# codemanagerinc
