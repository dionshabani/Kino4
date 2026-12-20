#include "../src/cinema.h"
#include <iostream>

using namespace std;

int checks = 0, failures = 0;

void expect(bool ok, const string& description) {
    ++checks;
    if (!ok) {
        ++failures;
        cout << "FAIL: " << description << '\n';
    }
}

bool contains(const string& text, const string& part) {
    return text.find(part) != string::npos;
}

bool sameSeats(const Cinema& a, const Cinema& b) {
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            if (a.taken[r][c] != b.taken[r][c]) return false;
    return true;
}

void testCore() {
    Cinema room;
    expect(bookedCount(room) == 0, "A new room is empty");
    int r, c;
    expect(parseSeat("a1", r, c) && r == 0 && c == 0, "a1 maps to [0][0]");
    expect(parseSeat("H10", r, c) && r == 7 && c == 9, "H10 maps to [7][9]");
    for (string bad : {"", "9", "I5", "B0", "C11", "D03", "B1!"})
        expect(!parseSeat(bad, r, c), "Reject invalid label '" + bad + "'");
    expect(price(5) == 5 && price(6) == 8, "Prices change after row F");
    loadExample(room);
    expect(bookedCount(room) == 20 && room.taken[0][2], "Demo has 20 seats including A3");
}

void testBooking() {
    Cinema room;
    string receipt = book(room, "a1 H10");
    expect(room.taken[0][0] && room.taken[7][9] && bookedCount(room) == 2,
           "Book A1 and H10 together");
    expect(contains(receipt, "EUR 13"), "Standard plus premium costs EUR 13");
    Cinema before = room;
    for (string bad : {"", "B1 B1", "B1 b1", "B2 A1", "B2 H11", "X1", "C0"}) {
        book(room, bad);
        expect(sameSeats(room, before), "No partial booking for '" + bad + "'");
        room = before;
    }
}

void testCancel() {
    Cinema room;
    for (int c = 3; c <= 6; ++c) room.taken[3][c] = true;
    room.taken[7][9] = true;
    Cinema before = room;
    for (string bad : {"", "D3", "D4-D8", "D7-D4", "D4-E4", "D0", "D4-", "D4-D5-D6"}) {
        cancel(room, bad);
        expect(sameSeats(room, before), "Keep the original seats for '" + bad + "'");
        room = before;
    }
    string message = cancel(room, "d4-D7");
    expect(bookedCount(room) == 1 && room.taken[7][9] && contains(message, "EUR 20"),
           "Cancel D4-D7 and refund EUR 20");
    message = cancel(room, "H10");
    expect(bookedCount(room) == 0 && contains(message, "EUR 8"), "Refund a single premium seat");
}

void testGroup() {
    Cinema room;
    for (string bad : {"", "1", "11", "-3", "3.5", "4a", "2 3", "99999999999999"}) {
        group(room, bad);
        expect(bookedCount(room) == 0, "Reject group size '" + bad + "'");
        room = Cinema{};
    }
    string receipt = group(room, "4");
    expect(bookedCount(room) == 4 && room.taken[3][3] && room.taken[3][4]
           && room.taken[3][5] && room.taken[3][6] && contains(receipt, "EUR 20"),
           "First group of four gets D4-D7 for EUR 20");
    group(room, "4");
    expect(bookedCount(room) == 8 && room.taken[4][3] && room.taken[4][6],
           "Second group gets E4-E7");
    room = Cinema{};
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; c += 2)
            room.taken[r][c] = true;
    Cinema before = room;
    group(room, "2");
    expect(sameSeats(room, before), "Do not split a group across isolated seats");
    for (int c = 0; c < COLS; ++c) room.taken[7][c] = false;
    receipt = group(room, "10");
    expect(bookedCount(room) == 45 && contains(receipt, "EUR 80"), "Book a full premium row");

    room = Cinema{};
    receipt = group(room, "3");
    expect(contains(receipt, "D4-D6") && contains(receipt, "EUR 15")
           && room.taken[3][3] && room.taken[3][4] && room.taken[3][5]
           && bookedCount(room) == 3, "Break ties by row, then by leftmost seat");
    before = room;
    group(room, "3x");
    expect(sameSeats(room, before), "Invalid sizes preserve existing reservations");

    // The only free pair straddles a row boundary. It cannot seat a group.
    for (auto& row : room.taken)
        for (bool& seat : row) seat = true;
    room.taken[0][9] = room.taken[1][0] = false;
    before = room;
    group(room, "2");
    expect(sameSeats(room, before), "A10 and B1 are in different rows");

    room.taken[0][8] = false;
    receipt = group(room, "2");
    expect(room.taken[0][8] && room.taken[0][9] && !room.taken[1][0]
           && bookedCount(room) == 79 && contains(receipt, "A9-A10")
           && contains(receipt, "EUR 10"), "Allow the last valid start in a row");

    room.taken[1][0] = true;
    before = room;
    receipt = group(room, "2");
    expect(sameSeats(room, before) && !contains(receipt, "Booked"),
           "A full room stays unchanged without a booking receipt");
}

void testSales() {
    Cinema room;
    string report = sales(room);
    expect(contains(report, "EUR 0") && contains(report, "0.0%"), "Empty room totals");
    loadExample(room);
    report = sales(room);
    expect(contains(report, "Standard 16") && contains(report, "Premium 4")
           && contains(report, "25.0%") && contains(report, "EUR 112"), "Demo room totals");
    for (auto& row : room.taken)
        for (bool& seat : row) seat = true;
    report = sales(room);
    expect(contains(report, "100.0%") && contains(report, "EUR 460"), "Full room totals");
    room.taken[7][9] = false;
    room.taken[0][0] = false;
    report = sales(room);
    expect(contains(report, "97.5%") && contains(report, "EUR 447"), "Recalculate after cancellations");
}

int main(int argc, char* argv[]) {
    string choice = argc > 1 ? argv[1] : "core";
    if (choice == "core" || choice == "all") testCore();
    if (choice == "booking" || choice == "all") testBooking();
    if (choice == "cancel" || choice == "all") testCancel();
    if (choice == "group" || choice == "all") testGroup();
    if (choice == "sales" || choice == "all") testSales();
    if (!checks) {
        cout << "Choose core, booking, cancel, group, sales or all.\n";
        return 2;
    }
    cout << checks - failures << "/" << checks << " checks passed (" << choice << ").\n";
    return failures == 0 ? 0 : 1;
}
