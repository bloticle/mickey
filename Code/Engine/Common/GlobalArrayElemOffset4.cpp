// Load a pointer from a global table and return the pointer offset by +4 bytes.

extern "C" {
extern char* Table[];

char* GlobalArrayElemOffset4(unsigned int index)
{
    return Table[index] + 4;
}
}
