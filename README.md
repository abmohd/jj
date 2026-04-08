*This project has been created as part of the 42 curriculum by abmoh-d, qabdel-r.*

# minishell

## Description

`minishell` is a small Unix shell written in C as part of the 42 curriculum.

The goal of this project is to reproduce the core behavior of a Unix shell and to better understand:
- interactive command interpretation
- process creation and synchronization
- pipes and file descriptors
- redirections
- environment management
- signal handling

This project implements the mandatory part of the Minishell subject. The shell:
- displays a prompt
- keeps a working history
- searches and launches executables using `PATH`, relative paths, or absolute paths
- handles single quotes and double quotes
- handles environment variable expansion
- handles `$?`
- supports pipes
- supports redirections: `<`, `>`, `>>`, `<<`
- implements the required built-ins:
  - `echo` with `-n`
  - `cd`
  - `pwd`
  - `export`
  - `unset`
  - `env`
  - `exit`
- handles `Ctrl-C`, `Ctrl-D`, and `Ctrl-\` in interactive mode

When behavior is unclear, Bash is used as the reference.

## Features

### Lexer and parser
The shell tokenizes the user input, validates the syntax, and builds internal command structures for execution.

### Expansion
The shell expands:
- environment variables such as `$HOME`
- the last exit status through `$?`

### Execution
The shell supports:
- built-in command execution
- external command execution through `execve`
- command pipelines
- redirections
- heredocs

### Signals
The shell handles interactive signals in a Bash-like way for the mandatory scope:
- `Ctrl-C` prints a new prompt on a new line
- `Ctrl-D` exits the shell
- `Ctrl-\` does nothing in interactive mode

## Instructions

### Requirements

To build and run this project, you need:
- `cc`
- `make`
- `readline`
- `history`
- `ncurses`

### Compilation

Build the project with:

```bash
make