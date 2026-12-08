#ifndef TRACER_H
#define TRACER_H

#include <string>

class Tracer
{
public:
    Tracer(const char* name, const char* filename, int line);
    ~Tracer();

private:
    std::string func;

    inline static int count = 0;

    static std::string indent();

    Tracer(const Tracer&) = delete;
    Tracer& operator = (const Tracer&) =delete;


};

#define TRACE(name) Tracer tracer_object((name), __FILE__, __LINE__)
#define TRACE_FUNC TRACE(__func__)

#endif