#include "cinema.h"
#include <cstdlib>

using namespace std;

static bool isBlockFree(const Cinema& room, int row, int start, int count) {
    for (int col = start; col < start + count; ++col) {
        if (room.taken[row][col]) return false;
    }
    return true;
}

string group(Cinema& room, const string& size) {
    // Match a valid group size exactly. Long or malformed input never gets converted.
    int count = 0;
    for (int n = 2; n <= COLS; ++n) {
        if (size == to_string(n)) {
            count = n;
            break;
        }
    }
    if (count == 0) return "Enter a group size from 2 to " + to_string(COLS) + ".";

    int bestRow = -1;
    int bestStart = -1;
    int bestScore = 0;

    for (int row = 0; row < ROWS; ++row) {
        for (int start = 0; start + count <= COLS; ++start) {
            if (!isBlockFree(room, row, start, count)) continue;

            // Use twice the distance so a midpoint between seats stays exact.
            int rowDistance = abs(2 * row - (ROWS - 1));
            int colDistance = abs(2 * start + count - COLS);
            int score = rowDistance + colDistance;

            // Keep the first tie, from row A to H and then left to right.
            if (bestRow == -1 || score < bestScore) {
                bestRow = row;
                bestStart = start;
                bestScore = score;
            }
        }
    }

    if (bestRow == -1) return "No adjacent block is available. No changes made.";

    // Only change the map after finding a complete block.
    int last = bestStart + count - 1;
    for (int col = bestStart; col <= last; ++col) {
        room.taken[bestRow][col] = true;
    }

    return "Booked " + seatName(bestRow, bestStart) + "-" + seatName(bestRow, last)
           + " together  |  EUR " + to_string(count * price(bestRow));
}
