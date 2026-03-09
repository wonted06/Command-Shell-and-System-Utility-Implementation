# Command Shell & System Utility
*A C-Based Systems Programming Project*

![C](https://img.shields.io/badge/C-Systems%20Programming-blue)
![Status](https://img.shields.io/badge/Status-Complete-success)
![Focus](https://img.shields.io/badge/Focus-Operating%20Systems-orange)

---

## Overview

This project is a **low-level systems programming implementation in C**, consisting of two components: a functional command shell for Linux, and a POSIX-based file utility for discovering executable programs.

The project was developed as part of **CMP-5013A Architectures and Operating Systems**, with a strong emphasis on **process management, POSIX system calls, and file system interaction**, rather than simply producing correct output.

---

## Key Features

- Custom interactive command shell with a dynamic prompt
- Process creation via `fork()` and `exec()`
- Built-in `cd` command using `chdir()` (explained why it can't be an external process)
- Built-in `exit` command with clean shell termination
- Graceful EOF handling (`Ctrl-D`)
- Executable file discovery using `opendir()`, `readdir()`, and `stat()`
- Support for colon-separated `$PATH`-style directory arguments
- Appropriate error handling throughout using `perror()`

---

## Core Functionality

### Part A — Simple Command Shell (`simple_shell.c`)

The shell performs the following steps:

1. Display a prompt showing the current working directory
2. Read a line of input from the user via `getline()`
3. Tokenise the input using `strtok_r()`
4. Handle built-in commands (`exit`, `cd`) directly in the shell process
5. For all other commands, `fork()` a child process and `execv()` the binary from `/bin/`
6. `waitpid()` until the child exits, then report the exit status
7. Repeat until `exit` is entered or EOF is received

### Part B — Executable File Utility (`executables.c`)

The utility performs the following steps:

1. Accept one or more command line arguments specifying directories to search
2. Handle colon-separated directory lists (e.g. the `$PATH` environment variable)
3. For each directory, enumerate all entries using `opendir()` / `readdir()`
4. Use `stat()` to check each entry's i-node metadata
5. Print the full path of any regular file with the user execute permission bit set
6. Default to the current working directory if no arguments are provided

---

## POSIX System Calls Used

- **Process management** — `fork()`, `execv()`, `waitpid()`, `_exit()`
- **Directory traversal** — `opendir()`, `readdir()`, `closedir()`
- **File metadata** — `stat()`, `S_ISREG()`, `S_IXUSR`
- **Working directory** — `getcwd()`, `chdir()`
- **Environment** — `getenv()`
- **I/O** — `getline()`, `fprintf()`, `perror()`

---

## Usage

### Building

```bash
gcc -o simple_shell simple_shell.c
gcc -o executables executables.c
```

### Running the Shell

```bash
./simple_shell
```

- Commands are looked up in `/bin/`
- The prompt displays your current working directory
- `cd <path>` changes directory
- `exit` or `Ctrl-D` exits the shell

Example session:
```
/home/user $ ls
/home/user $ cd Documents
/home/Documents $ pwd
/home/user/Documents $ exit
```

### Running the Executable Finder

```bash
# Search a specific directory
./executables ~/bin

# Search multiple directories
./executables ~/bin /usr/local/bin

# Search using $PATH (colon-separated)
./executables $PATH

# Search the current working directory (no arguments)
./executables
```

---

## Project Structure

| File | Description |
|------|-------------|
| `simple_shell.c` | Interactive command shell implementation |
| `executables.c` | Executable file discovery utility |
| `test.sh` | Basic shell test script |

---

## Skills Demonstrated

- Low-level systems programming in C
- POSIX process creation and management
- File system interaction via i-node metadata
- Directory traversal with POSIX APIs
- Signal-safe error handling with `perror()`
- Understanding of shell internals (why `cd` must be a built-in)
- Robust input parsing and tokenisation

---

## Academic Context

This project was completed as part of **CMP-5013A Architectures and Operating Systems** at the University of East Anglia, focusing on the design and implementation of low-level systems software in C.

While academic in origin, the project reflects real operating system concepts including how shells like `bash` and `sh` operate under the hood.

---

## License

This project is shared for educational and portfolio purposes only.
Please do not submit this work (or derivatives) as your own for academic assessment.

---

## Author

**Kurt Canillas**  
Computer Science Undergraduate
