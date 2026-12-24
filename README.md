# Kino4

Kino4 is a C++17 terminal application for one cinema screening. The seat map updates after each command. All four features are implemented and merged into `main`.

## Seats and prices

The room has 8 rows and 10 seats per row. Seats are labeled A1 through H10. Rows A–F cost EUR 5 per seat and rows G–H cost EUR 8. `[XX]` indicates a booked seat.

Reservations exist for the current session and reset when the application closes. Prices and refunds are simulated. The application has no payment service, database or persistent storage.

## Commands

| Command | Behavior |
| --- | --- |
| `book B3 B4` | Book one or more free seats and show the total. An invalid, occupied or repeated seat rejects the entire request. |
| `cancel B3` | Cancel one booked seat and show the refund. |
| `cancel D4-D7` | Cancel an inclusive range in one row. The endpoints must be valid and in increasing order, and every seat must be booked. A failed check leaves every seat unchanged. |
| `group 4` | Book 2–10 adjacent seats in a single row, selecting the free block closest to the center. If no block fits, leave the room unchanged. |
| `sales` | Show standard/premium ticket counts, occupancy to one decimal place, and current revenue. |
| `quit` | Close the session. |

Commands and seat letters accept either case. `sales` and `quit` accept no arguments. An empty line, unknown command or extra argument to either of those commands produces a usage message and returns to the menu.

Group seating checks all possible blocks. The score is `abs(2 * row - (ROWS - 1)) + abs(2 * start + count - COLS)`, with indices starting at zero. The lowest score wins. Ties favor the earlier row and then the lower seat number. Group size must match a whole-number string from `2` to `10`.

## Run locally

Install a C++17 compiler such as g++. Clone the repository and open a terminal in the project root.

```sh
git clone https://github.com/dionshabani/Kino4.git
cd Kino4
```

Compile all `.cpp` files, since `main.cpp` depends on the other source files.

### Windows PowerShell with MinGW-w64

```powershell
g++ -std=c++17 -Wall -Wextra src/main.cpp src/cinema.cpp src/booking.cpp src/cancel.cpp src/group.cpp src/sales.cpp -o kino4.exe
.\kino4.exe
```

### Linux or macOS

```sh
g++ -std=c++17 -Wall -Wextra src/*.cpp -o kino4
./kino4
```

Add `--demo` to start with 20 example reservations. Add `--plain` for output without terminal colors and screen clearing. Flags may be combined. Example reservations total 16 standard seats and 4 premium seats, with EUR 112 in sales.

## Run the tests

Compile the test program from the project root.

```sh
g++ -std=c++17 -Wall -Wextra tests/check.cpp src/cinema.cpp src/booking.cpp src/cancel.cpp src/group.cpp src/sales.cpp -o check
```

On Windows PowerShell, run the same build command above, then execute the generated program.

```powershell
.\check.exe all
```

On Linux or macOS, run the executable as follows.

```sh
./check all
```

The complete suite has 52 checks. Replace `all` with `core`, `booking`, `cancel`, `group` or `sales` to test one part.

The merged source passed all 52 checks on Linux using g++ with `-std=c++17 -Wall -Wextra -Werror -pedantic`. Manual terminal checks also covered complete booking/cancellation sessions, invalid and repeated seats, demo refunds, uppercase commands, invalid startup flags and end of input. Windows and macOS instructions are provided for local builds and were not executed during that verification.

## Demonstration

Start without `--demo`, then enter the following commands one at a time.

| Command | Expected result |
| --- | --- |
| `group 4` | Reserve D4–D7 for EUR 20. |
| `book D5` | Reject the occupied seat and leave the room unchanged. |
| `book H10` | Reserve a premium seat for EUR 8. |
| `cancel D4-D7` | Release the four standard seats and report a EUR 20 refund. |
| `sales` | Show 0 standard seats, 1 premium seat, 1.2% occupancy and EUR 8 in sales. |
| `quit` | Show `Session closed.` and exit. |

## Source files

| File | Purpose |
| --- | --- |
| `src/main.cpp` | Startup flags, terminal map, input parsing and command dispatch. |
| `src/cinema.h` | Shared room matrix, constants and function declarations. |
| `src/cinema.cpp` | Seat parsing, labels, pricing, booking counts and example data. |
| `src/group.cpp` | Group seating and adjacent-block validation. |
| `src/booking.cpp` | Individual and multiple seat bookings. |
| `src/cancel.cpp` | Cancellation and refunds. |
| `src/sales.cpp` | Ticket counts, occupancy and revenue. |
| `tests/check.cpp` | Core and feature checks. |

## Team submissions

| Contributor | Feature | Merged pull request |
| --- | --- | --- |
| [Dion Shabani](https://github.com/dionshabani) | Group seating | [#1](https://github.com/dionshabani/Kino4/pull/1) |
| [Doris Berisha](https://github.com/dorisberisha) | Sales report | [#2](https://github.com/dionshabani/Kino4/pull/2) |
| [Diell Zogaj](https://github.com/ddielliiii) | Seat booking | [#3](https://github.com/dionshabani/Kino4/pull/3) |
| [Dion Svarça](https://github.com/dionsvarca-cyber) | Cancellation | [#4](https://github.com/dionshabani/Kino4/pull/4) |

## Contribute

Read [the team guide in Albanian](TEAM.md). Pull the latest `main`, create a branch, make a focused change and test it. Push the branch and open a pull request describing the change and observed test results. Have a teammate review the change before merging. Keep generated executables out of Git.
