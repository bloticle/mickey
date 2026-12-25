// Forwarding thunk that drops the first argument (r3) and tail-calls with r4.
// Matches retail 8-byte thunks emitting `mr r3, r4; b Target`.

extern "C" {
void Target(void* arg);

void Thunk(void*, void* arg)
{
    Target(arg);
}
}
