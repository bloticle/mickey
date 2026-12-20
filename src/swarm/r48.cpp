// Provisional list unlink; retail REL .text 0x4013D8, inferred solely from field accesses.
struct Node48 { unsigned char unknown[16]; Node48* next; Node48* previous; };
extern "C" void fn_1_4013D8(Node48* node) {
    node->previous->next = node->next;
    node->next->previous = node->previous;
}
