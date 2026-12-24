// Static initializer that copies a four-word constant (65536.0f in every lane where checked)
// into a writable global.
// Many translation units contain the same initializer; the purpose of the value is unknown.
struct Record {
    int words[4];
};

extern "C" {
extern const Record Source;
extern Record Destination;

void InitializeRecord()
{
    Destination = Source;
}
}
