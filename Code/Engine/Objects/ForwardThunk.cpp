// Tail-call forwarding wrapper to another function.
// Matches retail 4-byte forwarding thunks that emit a single unconditional branch.

extern "C" {
void Target();

void Forward()
{
    Target();
}
}
