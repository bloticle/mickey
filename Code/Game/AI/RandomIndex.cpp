extern "C" {
int RandomInt();
extern const float randomMax, choiceCount;

int RandomIndex() {
    float fraction = (float)RandomInt() / randomMax;
    return (int)(choiceCount * fraction) % 4;
}
}
