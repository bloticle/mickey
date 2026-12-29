// Entity handle validation wrapper (REL, 128 B).
struct BaseA { int a[2]; };
struct BaseB { int b; };
struct Entity : BaseA, BaseB {};

struct EntityHolder {
    Entity* entity;
};

extern "C" {
extern void* world;
EntityHolder* GetHolder(char* self);
void MakeHandle(unsigned int* out, void* worldPtr, BaseB* entity);
EntityHolder* GetFallback();

EntityHolder* Entry(char* self) {
    EntityHolder* holder = GetHolder(self + FIELD_OFF);
    Entity* ent = holder->entity;
    if (ent != 0) {
        BaseB* adj = ent;
        void* w = world;
        unsigned int h;
        if (adj == 0) {
            h = 0;
        } else {
            MakeHandle(&h, w, adj);
        }
        if (h == 0) {
            return GetFallback();
        }
    }
    return holder;
}
}
