// Check whether self->str begins with the literal string Prefix.

extern "C" {
extern const char Prefix[];
unsigned int strlen(const char* s);
int strncmp(const char* a, const char* b, unsigned int n);

struct StringHolder {
    const char* str;
};

int StartsWithPrefix(const StringHolder* self)
{
    unsigned int len = strlen(Prefix);
    return strncmp(self->str, Prefix, len) == 0;
}
}
