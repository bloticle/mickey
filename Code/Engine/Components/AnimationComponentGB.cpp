#ifdef DRAFT_AnimationProperties
// REL .text+0x2F4D40 through 0x2F4F1C (exclusive). Sequence names are provisional.
#include "Components/ComponentProperties.h"

struct AnimationSequence {
    char unknown00[8];
    Name name;
};
struct SequenceList {
    char unknown00[0x38];
    AnimationSequence** sequences;
    unsigned short unknown3C;
    unsigned short count;
};
struct AnimationManager {
    char unknown00[0x18];
    SequenceList* list;
};
struct AnimationComponentGB : ComponentProperties {
    char unknown2C[0x74-0x2C];
    AnimationManager* manager;
};

extern "C" {
extern PropertyDescriptor* animationProperties[];
int BaseElementCount(ComponentProperties*, const Name*, unsigned*);
int BaseReadName(ComponentProperties*, const Name*, Name*, unsigned);
int BaseReadUnsigned(ComponentProperties*, const Name*, unsigned*, unsigned);
int BaseSerializable(ComponentProperties*, const Name*, unsigned char*);
unsigned SequenceID(AnimationManager*, const char*);

int GetElementCount(AnimationComponentGB* self, const Name* name, unsigned* out) {
    if (name->text == animationProperties[2]->fields[0].text ||
        name->text == animationProperties[3]->fields[0].text) {
        if (self->manager)
            *out = self->manager->list->count;
        else
            *out = 0;
        return 1;
    }
    return BaseElementCount(self, name, out);
}

int ReadSequenceName(AnimationComponentGB* self, const Name* name, Name* out, unsigned index) {
    PropertyDescriptor* descriptor = animationProperties[3];
    if (name->text == descriptor->fields[0].text) {
        if (!self->manager || index >= self->manager->list->count)
            return 0;
        CopyInternedName(out, self->manager->list->sequences[index]->name);
        return 1;
    }
    return BaseReadName(self, name, out, index);
}

int ReadSequenceID(AnimationComponentGB* self, const Name* name, unsigned* out, unsigned index) {
    PropertyDescriptor* descriptor = animationProperties[2];
    if (name->text == descriptor->fields[0].text) {
        if (!self->manager || index >= self->manager->list->count)
            return 0;
        *out = SequenceID(self->manager, self->manager->list->sequences[index]->name.text);
        return 1;
    }
    return BaseReadUnsigned(self, name, out, index);
}

int IsPropertySerializable(AnimationComponentGB* self, const Name* name, unsigned char* out) {
    if (name->text == animationProperties[2]->fields[0].text ||
        name->text == animationProperties[3]->fields[0].text) {
        *out = 0;
        return 1;
    }
    return BaseSerializable(self, name, out);
}
}
#endif
