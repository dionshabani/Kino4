#pragma once
#include <string>

constexpr int ROWS = 8;
constexpr int COLS = 10;
constexpr int STANDARD_ROWS = 6;
constexpr int STANDARD_PRICE = 5;
constexpr int PREMIUM_PRICE = 8;

struct Cinema {
    // false means free, true means booked. A1 is taken[0][0].
    bool taken[ROWS][COLS] = {};
};

// Shared helpers. Row and column indices start at zero.
bool parseSeat(const std::string& label, int& row, int& col);
std::string seatName(int row, int col);
int price(int row);
int bookedCount(const Cinema& room);
void loadExample(Cinema& room);

// Each feature owns a separate .cpp file. The menu prints the returned message.
std::string book(Cinema& room, const std::string& labels);
std::string cancel(Cinema& room, const std::string& range);
std::string group(Cinema& room, const std::string& size);
std::string sales(const Cinema& room);
