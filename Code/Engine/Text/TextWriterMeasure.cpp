// Text writer entry points: measure or print a string through a temporary copy of the writer.
// Narrow and wide character instances share each body. Members whose meaning is not
// visible in these functions are named after their offsets.
struct VariableArguments {
    char integers;
    char floats;
    char unknown02[2];
    char* stack;
    char* registers;
};
typedef VariableArguments ArgumentList[1];

struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
struct Color { unsigned value; };

struct Font {
    virtual void unknown08();
    virtual void unknown0C();
    virtual void unknown10();
    virtual void unknown14();
    virtual void unknown18();
    virtual void unknown1C();
    virtual void unknown20();
    virtual void unknown24();
    virtual void unknown28();
    virtual void unknown2C();
    virtual void unknown30();
    virtual int LineFeed() const;
};

struct TagProcessor;
struct TextWriter;
struct TextRect;

extern "C" {
extern const float lbl_8069EB10;    // 0.0f
extern const double lbl_8069EB18;   // bias used when converting a signed integer
extern TagProcessor DefaultTagProcessor;   // default tag processor
extern char* FormatBuffer;
extern unsigned FormatBufferSize;

void fn_8063E620(TextWriter* writer);
void fn_8063E9B0(TextWriter* writer, int release);
const Font* fn_8063EA00(const TextWriter* writer);
float fn_8063F690(const TextWriter* writer);
void fn_8063FA20(TextWriter* writer, float x, float y);
float fn_8063FA70(const TextWriter* writer);
float fn_8063FA80(const TextWriter* writer);
int FormatText(char* buffer, unsigned size, const char* format, ArgumentList arguments);
int TextLength(const char* text);
void MeasureText(TextWriter* writer, TextRect* rect, const char* text, int length);
void MeasureLine(TextWriter* writer, TextRect* rect, const char* text, int length);
float PrintText(TextWriter* writer, const char* text, int length);
}

struct TextRect {
    float left, top, right, bottom;

    TextRect() : left(lbl_8069EB10), top(lbl_8069EB10), right(lbl_8069EB10), bottom(lbl_8069EB10) {}
    float Width() const { return right - left; }
    float Height() const { return bottom - top; }
};

struct ColorPair {
    unsigned first, second;

    ColorPair(const ColorPair& other) : first(other.first), second(other.second) {}
};

struct TextWriter {
    unsigned field00;
    unsigned field04, field08, field0C, field10, field14, field18, field1C, field20;
    Vector2 scale;
    Vector3 cursor;
    Vector2 field38;
    unsigned short field40;
    unsigned char field42;
    unsigned char field43;
    float field44;
    const Font* font;
    float characterSpace;
    float lineSpace;
    int tabWidth;
    unsigned drawFlags;
    TagProcessor* tagProcessor;

    TextWriter(const TextWriter& other)
        : field00(other.field00), field04(other.field04), field08(other.field08), field0C(other.field0C), field10(other.field10),
          field14(other.field14), field18(other.field18), field1C(other.field1C), field20(other.field20),
          scale(other.scale), cursor(other.cursor), field38(other.field38), field40(other.field40),
          field42(other.field42), field43(other.field43), field44(other.field44), font(other.font),
          characterSpace(other.characterSpace), lineSpace(other.lineSpace), tabWidth(other.tabWidth),
          drawFlags(other.drawFlags), tagProcessor(other.tagProcessor)
    {
    }
    // Called explicitly: a destructor would add an out-of-line copy to this unit.
    void Destroy() { fn_8063E9B0(this, 0); }
    int LineFeed() const
    {
        const Font* current = fn_8063EA00(this);
        return current != 0 ? current->LineFeed() : 0;
    }
};

inline float ToFloat(int value)
{
    union {
        unsigned words[2];
        double number;
    } bits;
    bits.words[1] = value ^ 0x80000000;
    bits.words[0] = 0x43300000;
    return bits.number - lbl_8069EB18;
}

#define START_ARGUMENTS(list, last) __builtin_va_info(&list)
#define FORMAT_BUFFER() (FormatBuffer != 0 ? FormatBuffer : (char*)__alloca(FormatBufferSize))

inline void MeasureCopy(const TextWriter& source, TextRect* rect, const char* text, int length)
{
    TextWriter writer(source);
    MeasureText(&writer, rect, text, length);
    writer.Destroy();
}

inline float PrintCopy(TextWriter* self, const char* text, int length)
{
    TextWriter writer(*self);
    float width = PrintText(&writer, text, length);
    fn_8063FA20(self, fn_8063FA70(&writer), fn_8063FA80(&writer));
    writer.Destroy();
    return width;
}

extern "C" {
#if defined(CONSTRUCT)
TextWriter* ConstructWriter(TextWriter* self)
{
    fn_8063E620(self);
    self->characterSpace = lbl_8069EB10;
    self->lineSpace = lbl_8069EB10;
    self->tabWidth = 4;
    self->drawFlags = 0;
    self->tagProcessor = &DefaultTagProcessor;
    return self;
}
#elif defined(FORMAT_EXTENT)
float FormatExtent(const TextWriter* self, const char* format, ...)
{
    TextRect rect;
    ArgumentList arguments;
    START_ARGUMENTS(arguments, format);
    char* buffer = FORMAT_BUFFER();
    int length = FormatText(buffer, FormatBufferSize, format, arguments);
    MeasureCopy(*self, &rect, buffer, length);
    return rect.EXTENT();
}
#elif defined(FORMAT_RECT)
void FormatRect(const TextWriter* self, TextRect* rect, const char* format, ...)
{
    ArgumentList arguments;
    START_ARGUMENTS(arguments, format);
    char* buffer = FORMAT_BUFFER();
    int length = FormatText(buffer, FormatBufferSize, format, arguments);
    MeasureCopy(*self, rect, buffer, length);
}
#elif defined(FORMAT_RECT_LIST)
void FormatRectList(const TextWriter* self, TextRect* rect, const char* format, ArgumentList arguments)
{
    char* buffer = FORMAT_BUFFER();
    int length = FormatText(buffer, FormatBufferSize, format, arguments);
    MeasureCopy(*self, rect, buffer, length);
}
#elif defined(TEXT_EXTENT)
float TextExtent(const TextWriter* self, const char* text, int length)
{
    TextRect rect;
    MeasureCopy(*self, &rect, text, length);
    return rect.EXTENT();
}
#elif defined(STRING_EXTENT)
float StringExtent(const TextWriter* self, const char* text)
{
    int length = TextLength(text);
    TextRect rect;
    MeasureCopy(*self, &rect, text, length);
    return rect.EXTENT();
}
#elif defined(TEXT_RECT)
void MeasureRect(const TextWriter* self, TextRect* rect, const char* text, int length)
{
    MeasureCopy(*self, rect, text, length);
}
#elif defined(STRING_RECT)
void MeasureString(const TextWriter* self, TextRect* rect, const char* text)
{
    MeasureCopy(*self, rect, text, TextLength(text));
}
#elif defined(PRINT_FORMAT)
float PrintFormat(TextWriter* self, const char* format, ...)
{
    ArgumentList arguments;
    START_ARGUMENTS(arguments, format);
    char* buffer = FORMAT_BUFFER();
    int length = FormatText(buffer, FormatBufferSize, format, arguments);
    return PrintCopy(self, buffer, length);
}
#elif defined(PRINT_FORMAT_LIST)
float PrintFormatList(TextWriter* self, const char* format, ArgumentList arguments)
{
    char* buffer = FORMAT_BUFFER();
    int length = FormatText(buffer, FormatBufferSize, format, arguments);
    return PrintCopy(self, buffer, length);
}
#elif defined(PRINT_TEXT)
float Print(TextWriter* self, const char* text, int length)
{
    return PrintCopy(self, text, length);
}
#elif defined(PRINT_STRING)
float PrintString(TextWriter* self, const char* text)
{
    return PrintCopy(self, text, TextLength(text));
}
#elif defined(LINE_WIDTH)
float LineWidth(TextWriter* self, const char* text, int length)
{
    TextRect rect;
    TextWriter writer(*self);
    fn_8063FA20(&writer, lbl_8069EB10, lbl_8069EB10);
    MeasureLine(&writer, &rect, text, length);
    float width = rect.Width();
    writer.Destroy();
    return width;
}
#endif
}
