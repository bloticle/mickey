#pragma once

// IDs follow the independent event and variable tables in AnimationNames.cpp.
enum AnimationEventID { StopRunSkid = 17, EventCount = 543 };
enum AnimationVariable { MoodType = 17, NPCState = 48 };

struct Skeleton;
extern "C" void SendAnimationEvent(Skeleton*, int);
