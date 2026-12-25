// Call two zero-argument functions sequentially.

extern "C" {
void First();
void Second();

void CallTwo()
{
    First();
    Second();
}
}
