#include "tracer.h"

#include <iostream>

Tracer::Tracer(const char* name, const char* filename, int line)
    : func{name}
{
    std::cerr<< indent() << "IN --> " << func
             << " [" << filename << ": "  << line << "]"  <<std::endl;
    ++count;
}

Tracer::~Tracer()
{
    --count;
    std::cerr << indent() << "OUT <-- " << func << std::endl;
}

 std::string Tracer::indent()
{
    constexpr char tab[] = ". ";
    std::string space;

    for(int i{0}; i < count; ++i)
        space += tab;

    return space;  
}