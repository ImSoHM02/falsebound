// Reconstructed from the GYFEA4 binary. The unit name is provisional: the original holds the out-of-line members of
// std::exception (0x80059038) and, with them, its vtable (.data), RTTI record (.sdata) and name strings (.rodata).

void operator delete(void* ptr) throw();

namespace std {
class exception {
public:
    exception() throw() {}
    virtual ~exception() throw();
    virtual const char* what() const throw();
};

exception::~exception() throw() {}

const char* exception::what() const throw()
{
    return "exception";
}
} // namespace std
