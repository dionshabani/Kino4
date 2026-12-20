# Kino4

Kino4 is a C++17 cinema booking project for one screening. The terminal displays 80 seats in eight rows. Rows A–F cost €5 per seat and rows G–H cost €8. The map updates after each command. Closing the program clears the seats.

## Project status

The live map, command menu, seat parser and demo data are available. Features under development show a short message until the corresponding pull request is merged.

| Command | Expected behavior | Source | Status |
| --- | --- | --- | --- |
| `book B3 B4` | Book both seats for €10. Reject the entire request if either is unavailable. | `src/booking.cpp` | Planned |
| `cancel B3` or `cancel D4-D7` | Release one seat or an inclusive range and calculate the refund. | `src/cancel.cpp` | Planned |
| `group 4` | Book the four neighboring seats closest to the center. | `src/group.cpp` | Ready |
| `sales` | Show ticket counts, occupancy and revenue. | `src/sales.cpp` | Planned |
| `quit` | Close the current session. | `src/main.cpp` | Ready |

## Run locally

Install a C++17 compiler such as g++. Open the project folder in a terminal. The compiler needs **all** the source files. Running only main.cpp will miss the functions in the other files.

### Windows PowerShell with MinGW-w64

```powershell
g++ -std=c++17 -Wall -Wextra src/main.cpp src/cinema.cpp src/booking.cpp src/cancel.cpp src/group.cpp src/sales.cpp -o kino4.exe
.\kino4.exe --demo
```

### Linux or macOS

```sh
g++ -std=c++17 -Wall -Wextra src/*.cpp -o kino4
./kino4 --demo
```

Omit `--demo` for an empty room. The example starts with 20 booked seats. Use `--plain` if the terminal shows escape codes. A terminal at least 80 columns by 26 lines is comfortable.

## Try a group booking

Start the program with an empty room. Enter `group 4` twice. The first group gets D4–D7 and the second gets E4–E7 for €20 each. Enter `group 11` to see an invalid request leave all eight bookings intact.

The command accepts 2 to 10 people. It checks every free block in a single row and picks the one whose midpoint is closest to the center of the room. Ties favor the earlier row, then the lower seat number. A request that cannot fit leaves the map unchanged.

## Run the checks

Build the test program from the same folder. Repeat the build after editing a source file.

```sh
g++ -std=c++17 -Wall -Wextra tests/check.cpp src/cinema.cpp src/booking.cpp src/cancel.cpp src/group.cpp src/sales.cpp -o check
```

Run `./check core` on Linux or macOS, or `.\check.exe core` in PowerShell. Replace `core` with `booking`, `cancel`, `group`, `sales` or `all`. Run the core checks plus the suite for each implemented feature. Use `all` after all four features are integrated. The tests for unfinished commands will fail until those commands are implemented.

## Contribute

Read [the team guide in Albanian](TEAM.md), pull the latest main, then create one feature branch. Build and test the change, push the branch and open a pull request to main. Ask a teammate to test a normal case and an edge case before merging. Keep executable files out of Git.
