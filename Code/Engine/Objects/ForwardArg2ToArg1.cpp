// Forwarding thunk that drops the second argument (r4) and tail-calls with (r3, r5).
// Matches retail 8-byte thunks emitting `mr r4, r5; b Target`.

extern "C" {
void Target(void* self, void* arg);

void Thunk(void* self, void*, void* arg)
{
    Target(self, arg);
}
}
