#pragma fp_contract on
struct Point { float x, y; };
struct Matrix { float a,b,c,d,e,f; };
extern "C" {
#if MATH_UNIT == 0x80120E14
void fn_80120E14(const Matrix* m, Point* out, const Point* p) {
    float x = m->c + (m->a*p->x + m->b*p->y);
    float y = m->f + (m->d*p->x + m->e*p->y);
    out->x = x;
    out->y = y;
}
#endif
#if MATH_UNIT == 0x80122E48
float fn_80122E48(const Point* a, const Point* b, const Point* c) {
    return (c->x - b->x)*(b->y - a->y) - (c->y - b->y)*(b->x - a->x);
}
#endif
#if MATH_UNIT == 0x80133B74
float fn_80133B74(const Point* a, const Point* b) {
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    return dx*dx + dy*dy;
}
#endif
}
