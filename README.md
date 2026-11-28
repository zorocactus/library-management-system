# Library Management System

A library management system written in C, available in two versions:

- `interface/`: a graphical interface built with GTK.
- `terminal/`: a terminal-based interface.

Both versions support adding, searching, borrowing, and returning books. Borrow requests for unavailable books are kept in a queue, and recently returned books are tracked with a stack.

## Graphical interface

The following is an illustration of the GTK interface layout, not a screenshot captured from the running application.

![Illustration of the GTK library interface](interface/interface-illustration.svg)

## Data files

Each version has its own data files:

- `book.txt` stores the book inventory.
- `queue.txt` stores pending borrow requests.
- `stack.txt` stores recently returned books.

Run each version from its own directory so it reads and writes the correct data files.

## Build

### Terminal version

Requires a C compiler such as GCC:

```sh
cd terminal
gcc library.c -o library
```

Run `./library` on Linux/macOS, or `.\library.exe` on Windows.

### GTK version

Requires GCC and the GTK 3 development libraries. On Linux systems with `pkg-config`:

```sh
cd interface
gcc LIBRARY.c -o library $(pkg-config --cflags --libs gtk+-3.0)
```

## Notes

In the terminal version, enter book titles and author names without spaces, using `_` in place of spaces.
