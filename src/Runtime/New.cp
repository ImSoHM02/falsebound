// Reconstructed from the GYFEA4 binary. The original unit name is unknown: the original holds only operator delete at
// 0x80058FEC (the rest of a Metrowerks New.cp was dead-stripped). Self-contained: MSL's stddef.h clashes with C++
// keywords.

extern "C" {
void free(void*);
}

void operator delete(void* ptr) throw()
{
    if (ptr) {
        free(ptr);
    }
}
