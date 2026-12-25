// Direct tail-call alias to another function.

extern "C" {
void AliasTarget();

void TailAlias()
{
    AliasTarget();
}
}
