// Derive one uniform value from the diagonal of a 3x4 matrix and store it on three axes.
// The owning class is unknown; it keeps the three values at offset 0xC0.
struct Matrix {
    float m[3][4];
};
struct Object {
    char unknown0[0xc0];
    float x, y, z;
};

inline float Larger(float a, float b) { return a > b ? a : b; }
inline float Smaller(float a, float b) { return a < b ? a : b; }

extern "C" {
#ifdef LARGEST_INVERSE
extern const float minimum;
extern const float one;

void SetInverse(Object* object, const Matrix* matrix)
{
    float value = Larger(Larger(matrix->m[0][0], matrix->m[1][1]), matrix->m[2][2]);
    if (value > minimum)
        value = one / value;
    else
        value = minimum;
    object->x = value;
    object->y = value;
    object->z = value;
}
#endif

#ifdef SMALLEST_DIAGONAL
void SetSmallest(Object* object, const Matrix* matrix)
{
    float value = Smaller(Smaller(matrix->m[0][0], matrix->m[1][1]), matrix->m[2][2]);
    object->x = value;
    object->y = value;
    object->z = value;
}
#endif
}
