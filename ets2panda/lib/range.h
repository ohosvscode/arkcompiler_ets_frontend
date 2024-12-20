#ifndef RANGE_H
#define RANGE_H

#include "position.h"

namespace ark::es2panda::demo {
class Range {
public:
    Position start;  // Start position
    Position end;    // End position

    Range(Position start_pos = Position(), Position end_pos = Position()) : start(start_pos), end(end_pos) {}

    void print() const
    {
        start.print();
        std::cout << " - ";
        end.print();
    }
};
}  // namespace ark::es2panda::demo

#endif  // RANGE_H
