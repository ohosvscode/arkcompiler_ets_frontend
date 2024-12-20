#ifndef LOCATION_H
#define LOCATION_H

#include <string>
#include "range.h"

namespace ark::es2panda::demo {
class Location {
public:
    Location(const std::string &uri = "", const Range &range = Range()) : uri_(uri), range_(range) {}

    void print() const
    {
        std::cout << "URI: " << uri_ << "\n";
        range_.print();
    }

    std::string getUri()
    {
        return uri_;
    }

    Range getRange()
    {
        return range_;
    }

private:
    std::string uri_;  // The URI of the document
    Range range_;      // The range of the diagnostic in the document
};
}  // namespace ark::es2panda::demo

#endif  // LOCATION_H
