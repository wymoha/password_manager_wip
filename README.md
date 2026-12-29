# Password Manager

A small terminal password manager written in C++20. A learning project, still a work in progress.

> **Do not store real passwords in it.** Everything is saved as plain text, with no encryption and no master password.

## Features

- Add an entry (name, username, password)
- Find an entry, with the password hidden until you ask to see it
- Delete an entry
- List all entries

## Requirements

- Linux (the hidden password input uses `termios`)
- A compiler with C++20 support, such as a recent `g++`
- `make`

## Build and run

```sh
make run
```

`make` builds without running, and `make clean` removes the binary.

## Usage

Pick an option from the menu and press Enter:

| Key | Action |
|---|---|
| `1` | Find an entry |
| `2` | New entry |
| `3` | Delete an entry |
| `4` | List all entries |
| `q` | Quit |

Leaving a field empty cancels. Commas are not allowed in any field.

## Storage

Entries are written to `file.csv` in the folder you run the program from. Despite the name, fields are separated by the unit separator character (`0x1F`), not commas.

## Project layout

| File | Contents |
|---|---|
| `main.cpp` | Menu loop and the actions |
| `vault.hpp`, `vault.cpp` | The data: load, save, add, search, remove |
| `ui.hpp`, `ui.cpp` | Terminal interface |

## Known issues

- Saved entries are not yet restored correctly after a restart.

## To do

- [ ] Fix loading and saving
- [ ] Encrypt the stored file
- [ ] Add a master password
