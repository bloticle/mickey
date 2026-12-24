// Update a scene node for the current time: its listed effects, its linked
// controllers, and finally its own bounds and transform hooks.
struct UpdateParameters {
    char unknown00[12];
    float time;
};

#define SLOTS4(n) virtual void Slot##n##A(); virtual void Slot##n##B(); virtual void Slot##n##C(); virtual void Slot##n##D();
struct TimedObject {
    SLOTS4(0) SLOTS4(1) SLOTS4(2) SLOTS4(3)
    virtual void Slot16();
    virtual void UpdateProperty(float time);
    virtual void UpdateController(float time);
    virtual void Slot19();
    SLOTS4(5) SLOTS4(6)
    virtual void UpdateTransform();
    virtual void UpdateBounds();

    unsigned references;
    unsigned unknown08;
    TimedObject* controllers;
    char unknown10[8];
    unsigned short flags;
};
struct ListNode {
    ListNode* next;
    ListNode* previous;
    TimedObject* element;
};
struct Controller : TimedObject {
    char unknown1C[20];
    Controller* next;
};

inline TimedObject*& NextElement(ListNode*& position)
{
    TimedObject*& element = position->element;
    position = position->next;
    return element;
}

extern "C" void UpdateNode(TimedObject* node, UpdateParameters& parameters)
{
    float time = parameters.time;
    if (node->flags & 8) {
        ListNode* position = *reinterpret_cast<ListNode**>(reinterpret_cast<char*>(node) + 0x9C);
        while (position) {
            TimedObject* property = NextElement(position);
            if (property && property->controllers)
                property->UpdateProperty(time);
        }
    }
    Controller* controller = static_cast<Controller*>(node->controllers);
    while (controller) {
        controller->UpdateController(time);
        controller = controller->next;
    }
    if (node->flags & 4) {
        node->UpdateTransform();
        node->UpdateBounds();
    }
}
