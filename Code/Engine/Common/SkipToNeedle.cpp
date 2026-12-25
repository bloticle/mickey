// Search a {data, len} string view for Needle, advance past it if found, and return the end offset
// (or 0xF000 if not found).

extern "C" {
extern const char Needle[];
unsigned int strlen(const char* s);
int strncmp(const char* a, const char* b, unsigned int n);

struct StringView {
    const char* data;
    unsigned int len;
};

int SkipToNeedle(StringView* view)
{
    unsigned int i;
    unsigned int needleLen;
    int result;
    unsigned int end;
    result = 0xF000;
    needleLen = strlen(Needle);
    for (i = 0; (end = i + needleLen) <= view->len; ++i) {
        if (strncmp(view->data + i, Needle, needleLen) == 0) {
            result = static_cast<int>(end);
            break;
        }
    }
    if (result != 0xF000) {
        if (static_cast<unsigned int>(result) <= view->len) {
            view->data += static_cast<unsigned int>(result);
            view->len -= static_cast<unsigned int>(result);
        } else {
            view->data = 0;
            view->len = 0;
        }
    }
    return result;
}
}
