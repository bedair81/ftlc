#pragma once
namespace unit {
inline int late() {  // LATE has internal linkage in a file that defines it before this
    extern const int LATE;
    return LATE;
}
}
