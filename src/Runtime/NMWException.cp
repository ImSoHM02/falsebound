// Reconstructed from the GYFEA4 binary (Metrowerks NMWException.cp). Self-contained: MSL's stdbool.h and stddef.h
// clash with C++ keywords.

extern "C" {
void free(void*);
void abort(void);
}

namespace std {
class exception {
public:
    exception() throw() {}
    virtual ~exception() throw();
    virtual const char* what() const throw();
};

typedef void (*unexpected_handler)();
typedef void (*terminate_handler)();

void terminate();
void unexpected();
} // namespace std

void operator delete(void* ptr) throw()
{
    if (ptr) {
        free(ptr);
    }
}

namespace std {
exception::~exception() throw() {}

const char* exception::what() const throw()
{
    return "exception";
}
} // namespace std

static void dthandler();
static void duhandler();

static std::terminate_handler thandler = dthandler;
static std::unexpected_handler uhandler = duhandler;

extern "C" char __throw_catch_compare(const char* throwtype, const char* catchtype, int* offset_result)
{
    const char* cptr1;
    const char* cptr2;

    *offset_result = 0;
    if ((cptr2 = catchtype) == 0) {
        return 1;
    }

    cptr1 = throwtype;
    if (*cptr2 == 'P') {
        cptr2++;
        if (*cptr2 == 'C') {
            cptr2++;
        }
        if (*cptr2 == 'V') {
            cptr2++;
        }
        if (*cptr2 == 'v') {
            if (*cptr1 == 'P' || *cptr1 == '*') {
                return 1;
            }
        }
        cptr2 = catchtype;
    }

    switch (*cptr1) {
    case '*':
    case '!':
        if (*cptr1++ != *cptr2++) {
            return 0;
        }
        for (;;) {
            if (*cptr1 == *cptr2++) {
                if (*cptr1++ == '!') {
                    int offset;
                    for (offset = 0; *cptr1 != '!';) {
                        offset = offset * 10 + *cptr1++ - '0';
                    }
                    *offset_result = offset;
                    return 1;
                }
            } else {
                while (*cptr1++ != '!') {
                }
                while (*cptr1++ != '!') {
                }
                if (*cptr1 == 0) {
                    return 0;
                }
                cptr2 = catchtype + 1;
            }
        }
    }

    while ((*cptr1 == 'P' || *cptr1 == 'R') && *cptr1 == *cptr2) {
        cptr1++;
        cptr2++;
        if (*cptr2 == 'C') {
            if (*cptr1 == 'C') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'C') {
            return 0;
        }
        if (*cptr2 == 'V') {
            if (*cptr1 == 'V') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'V') {
            return 0;
        }
    }

    while (*cptr1 == *cptr2) {
        if (*cptr1 == 0) {
            return 1;
        }
        cptr1++;
        cptr2++;
    }
    return 0;
}

namespace std {
void unexpected()
{
    uhandler();
}

void terminate()
{
    thandler();
}
} // namespace std

static void duhandler()
{
    thandler();
}

static void dthandler()
{
    abort();
}
