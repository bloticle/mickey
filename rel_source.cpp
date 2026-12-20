// SEME4Q REL 1 .text [0x25E0E8, 0x25E150). Names encode section offsets.
// Each accessor reads a base pointer from offset zero of its first argument.
// Byte offsets are observed. Record identity, field types and constness are provisional.
struct RecordView {
    unsigned char* base;
};

extern "C" {
unsigned char* fn_1_25E0E8(const RecordView* view) { return view->base + 0x010; }
unsigned char* fn_1_25E0F4(const RecordView* view) { return view->base + 0x158; }
unsigned char* fn_1_25E100(const RecordView* view) { return view->base + 0x2C5; }
unsigned char* fn_1_25E10C(const RecordView* view) { return view->base + 0x310; }
unsigned char* fn_1_25E118(const RecordView* view) { return view->base + 0x2CE; }
unsigned char* fn_1_25E124(const RecordView* view) { return view->base + 0x1D8; }
unsigned char* fn_1_25E130(const RecordView* view) { return view->base + 0x298; }
unsigned char* fn_1_25E13C(const RecordView* view) { return view->base + 0x2B4; }
unsigned char* fn_1_25E148(const RecordView* view) { return view->base; }
}
