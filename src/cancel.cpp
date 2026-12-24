#include "cinema.h"

using namespace std;

string cancel(Cinema& room, const string& range) {
    size_t dash = range.find('-');
    string first = range.substr(0, dash);
    string last = (dash == string::npos) ? first : range.substr(dash + 1);

    int row, start;
    int lastRow, finish;
    if (!parseSeat(first, row, start) || !parseSeat(last, lastRow, finish)
        || row != lastRow || start > finish) {
        return "Use one seat or an increasing range in one row, e.g. cancel D4-D7.";
    }

    // Kontrollo tere intervalin para se ta lirosh ndonjeren ulese.
    for (int col = start; col <= finish; ++col) {
        if (!room.taken[row][col]) {
            return seatName(row, col) + " is already free. No changes made.";
        }
    }

    for (int col = start; col <= finish; ++col) {
        room.taken[row][col] = false;
    }

    string seats = seatName(row, start);
    if (start != finish) seats += "-" + seatName(row, finish);
    int refund = (finish - start + 1) * price(row);

    return "Cancelled " + seats + "  |  Refund EUR " + to_string(refund);
}
