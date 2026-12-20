#include "cinema.h"
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

using namespace std;

// In a terminal we redraw the map in place. A plain log also works in IDEs.
bool supportsColor() {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    return GetConsoleMode(out, &mode) && SetConsoleMode(out, mode | 0x0004);
#else
    return isatty(STDOUT_FILENO) && isatty(STDIN_FILENO);
#endif
}

void draw(const Cinema& room, const string& message, bool color) {
    const string reset = color ? "\033[0m" : "";
    const string mint = color ? "\033[1;96m" : "";
    const string gold = color ? "\033[1;93m" : "";
    const string pink = color ? "\033[1;91m" : "";
    const string dim = color ? "\033[90m" : "";
    if (color) cout << "\033[2J\033[H";

    int sold = bookedCount(room);
    cout << "\n  " << mint << "K I N O  4" << reset << "     /     SCREEN 01"
         << "       " << ROWS * COLS - sold << " free  /  " << sold << " booked\n\n";
    cout << dim << "      -------------------- SCREEN --------------------\n\n" << reset;
    for (int r = 0; r < ROWS; ++r) {
        bool premium = r >= STANDARD_ROWS;
        if (r == STANDARD_ROWS) cout << '\n';
        cout << "  " << (premium ? gold : mint) << char('A' + r) << reset << "   ";
        for (int c = 0; c < COLS; ++c) {
            if (room.taken[r][c]) cout << pink << "[XX]";
            else cout << (premium ? gold : mint) << '[' << setw(2) << c + 1 << ']';
            cout << reset << ' ';
        }
        cout << dim << "  EUR " << price(r) << reset << '\n';
    }
    cout << "\n  " << mint << "A-F Standard" << gold << "     G-H Premium"
         << pink << "     [XX] Booked" << reset << "\n\n";
    cout << "  book B3 B4     cancel B3     cancel D4-D7     group 4\n"
         << "  sales          quit\n\n"
         << "  " << message << "\n\n  " << mint << "> " << reset << flush;
}

int main(int argc, char* argv[]) {
    Cinema room;
    bool plain = false;
    for (int i = 1; i < argc; ++i) {
        string flag = argv[i];
        if (flag == "--demo") loadExample(room);
        else if (flag == "--plain") plain = true;
        else {
            cerr << "Usage: kino4 [--demo] [--plain]\n";
            return 1;
        }
    }
    bool color = !plain && supportsColor();
    string message = "Type a command below. Seats reset when you quit.";
    string line;
    while (true) {
        draw(room, message, color);
        if (!getline(cin, line)) break;

        istringstream input(line);
        string command, args;
        input >> command;
        for (char& ch : command)
            ch = char(tolower(static_cast<unsigned char>(ch)));
        getline(input >> ws, args);
        size_t end = args.find_last_not_of(" \t\r");
        if (end != string::npos) args.erase(end + 1);

        if (command == "book") message = book(room, args);
        else if (command == "cancel") message = cancel(room, args);
        else if (command == "group") message = group(room, args);
        else if (command == "sales" && args.empty()) message = sales(room);
        else if (command == "quit" && args.empty()) break;
        else message = "Use one of the commands shown above.";
    }
    cout << "Session closed.\n";
}
