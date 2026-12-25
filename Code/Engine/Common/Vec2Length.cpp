// Return 2D vector length sqrt(x*x + y*y).

extern "C" {
double sqrt_fn(float x);

struct Vec2 {
    float x;
    float y;
};

float Vec2Length(const Vec2* v)
{
    return static_cast<float>(sqrt_fn(v->x * v->x + v->y * v->y));
}
}
