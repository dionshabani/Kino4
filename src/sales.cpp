#include "cinema.h"
#include <iomanip>
#include <sstream>

using namespace std;

string sales(const Cinema& room) {
    int standard = 0;
    int premium = 0;

    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (room.taken[row][col]) {
                if (row < STANDARD_ROWS) ++standard;
                else ++premium;
            }
        }
    }

    int sold = standard + premium;
    int revenue = standard * STANDARD_PRICE + premium * PREMIUM_PRICE;
    // 100.0 e ben pjesetimin me presje dhjetore.
    double occupancy = 100.0 * sold / (ROWS * COLS);

    ostringstream result;
    result << "Standard " << standard << "  |  Premium " << premium
           << "  |  " << fixed << setprecision(1) << occupancy << "% full"
           << "  |  EUR " << revenue;
    return result.str();
}
