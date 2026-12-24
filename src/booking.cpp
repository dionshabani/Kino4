#include "cinema.h"
#include <sstream>

using namespace std;

string book(Cinema& room, const string& labels) {
    istringstream input(labels);
    string label;
    string seats;
    int total = 0;

    
    Cinema next = room;
    while (input >> label) {
        int row, col;
        if (!parseSeat(label, row, col)) {
            return "Invalid seat. Use A1 to H10. No changes made.";
        }
        if (next.taken[row][col]) {
            return seatName(row, col)
                   + " is already booked or repeated. No changes made.";
        }

        next.taken[row][col] = true;
        seats += " " + seatName(row, col);
        total += price(row);
    }

    if (seats.empty()) return "Enter seats, e.g. book B3 B4.";

    room = next;
    return "Booked" + seats + "  |  EUR " + to_string(total);
}
