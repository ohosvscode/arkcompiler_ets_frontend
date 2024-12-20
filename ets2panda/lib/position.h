#ifndef POSITION_H
#define POSITION_H
#include <iostream>


namespace ark::es2panda::demo {
class Position {
public:
    Position(unsigned int line_num = 0, unsigned int character_pos = 0) : line_(line_num), character_(character_pos) {}

    void print() const
    {
        std::cout << "Line: " << line_ << ", Character: " << character_;
    }

    unsigned int getLine()
    {
        return line_;
    }

    unsigned int getCharacter()
    {
        return character_;
    }

private:
    unsigned int line_;       // Line number
    unsigned int character_;  // Character position in the line
};
}  // namespace ark::es2panda::demo

#endif  // POSITION_H