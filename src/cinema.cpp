#include "cinema.h"
#include <cctype>

using namespace std;

bool parseSeat(const string& label, int& row, int& col) {
    if (label.size() < 2 || label.size() > 3) return false;

    int r = toupper(static_cast<unsigned char>(label[0])) - 'A';
    if (r < 0 || r >= ROWS || label[1] == '0') return false;

    int number = 0;
    for (size_t i = 1; i < label.size(); ++i) {
        if (label[i] < '0' || label[i] > '9') return false;
        number = number * 10 + (label[i] - '0');
    }
    if (number < 1 || number > COLS) return false;

    row = r;
    col = number - 1;
    return true;
}

string seatName(int row, int col) {
    return string(1, char('A' + row)) + to_string(col + 1);
}

int price(int row) {
    return row < STANDARD_ROWS ? STANDARD_PRICE : PREMIUM_PRICE;
}

int bookedCount(const Cinema& room) {
    int count = 0;
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            if (room.taken[r][c]) ++count;
    return count;
}

void loadExample(Cinema& room) {
    room = Cinema{};
    const string example[] = {
        "A3", "A4", "B6", "B7", "B8", "C2", "C3", "C9",
        "D1", "D2", "D9", "E5", "E6", "F3", "F4", "F5",
        "G7", "G8", "H2", "H3"
    };
    for (const string& label : example) {
        int r, c;
        if (parseSeat(label, r, c)) room.taken[r][c] = true;
    }
}
