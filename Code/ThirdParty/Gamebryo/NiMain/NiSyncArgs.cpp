class NiSyncArgs {
public:
    enum SyncPoint {
        SYNC_ANY = 0x8000,
        SYNC_UPDATE = 0x8010,
        SYNC_POST_UPDATE = 0x8020,
        SYNC_VISIBLE = 0x8030,
        SYNC_RENDER = 0x8040,
        SYNC_PHYSICS_SIMULATE = 0x8050,
        SYNC_PHYSICS_COMPLETED = 0x8060,
        SYNC_REFLECTIONS = 0x8070,
        SYNC_UI = 0x8080,
        SYNC_CHRONO_UPDATE = 0x8090
    };
    static const char* GetSyncPointName(SyncPoint uiSyncPt);
};

const char* NiSyncArgs::GetSyncPointName(SyncPoint uiSyncPt)
{
    switch (uiSyncPt)
    {
    case SYNC_ANY:
        return "SyncAny";
    case SYNC_UPDATE:
        return "SyncUpdate";
    case SYNC_POST_UPDATE:
        return "SyncPostUpdate";
    case SYNC_VISIBLE:
        return "SyncVisible";
    case SYNC_RENDER:
        return "SyncRender";
    case SYNC_PHYSICS_SIMULATE:
        return "SyncPhysicsSimulate";
    case SYNC_PHYSICS_COMPLETED:
        return "SyncPhysicsCompleted";
    case SYNC_REFLECTIONS:
        return "SyncReflections";
    default:;
    }

    return "SyncPointUnknown";
}
