// Positions sampled by the free camera ground plane.

struct PlaneSample { float x,y,z; };
struct SampleArray {
    PlaneSample* data;
    unsigned short count, capacity;
};
struct SampleAllocator { unsigned state; };

extern "C" {
struct SampleTag { unsigned id; };
PlaneSample* Resize(SampleAllocator*, PlaneSample*, unsigned, unsigned, const SampleTag&);
PlaneSample* Allocate(SampleAllocator*, unsigned, const SampleTag&);
void Free(SampleAllocator*, PlaneSample*);
const int& GetCount(void*);
void StoreCount(void*,const int&);

inline void Compact(SampleArray* samples) {
    if (samples->count != samples->capacity && samples->data) {
        SampleAllocator release, resize;
        if (samples->count) {
            SampleTag tag = {0};
            samples->data = Resize(&resize,samples->data,samples->count,samples->count,tag);
        } else {
            Free(&release,samples->data);
            samples->data = 0;
        }
        samples->capacity = samples->count;
    }
}

inline void Grow(SampleArray* samples,int extra) {
    if (extra > 0) {
        unsigned short capacity = samples->capacity + (unsigned short)extra;
        SampleAllocator allocate, resize;
        SampleTag allocationTag, resizeTag;
        if (samples->data) {

            resizeTag.id = 0;
            samples->data = Resize(&resize,samples->data,samples->count,capacity,resizeTag);
        } else {

            allocationTag.id = 0;
            samples->data = Allocate(&allocate,capacity*sizeof(PlaneSample),allocationTag);
        }
        samples->capacity = capacity;
    }
}

#ifdef RANGE_ResetSamples
void CompactSamples(SampleArray* samples) {
    Compact(samples);
}
#endif

#ifdef RANGE_InitSamples
void InitSamples(SampleAllocator*,PlaneSample* data,int count,const PlaneSample& sample) {
    for (int i = 0; i < count; ++i) {
        data[i].x = sample.x;
        data[i].y = sample.y;
        data[i].z = sample.z;
    }
}
#endif

#ifdef RANGE_GrowSamples
void GrowSamples(SampleArray* samples,int extra) {
    Grow(samples,extra);
}
#endif

}
