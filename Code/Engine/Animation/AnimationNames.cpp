#include "Animation/AnimationEventList.h"
#include "Animation/AnimationTable.h"

struct MemoryRouter {
    char unknown[16];
    void* heap;
};

extern "C" {
MemoryRouter* GetMemoryRouter();
void ReserveArray(void*, AnimationTable*, int, int);
void AddName(AnimationTable*, const char*, int);

inline void Reserve(AnimationTable* table, int count) {
    void* heap = GetMemoryRouter()->heap;
    if ((int)(table->capacity & 0x3FFFFFFF) < count)
        ReserveArray(heap, table, count, sizeof(*table->data));
}

#ifdef RANGE_BuildAttributes
void BuildAttributes(AnimationTable* table) {
    Reserve(table, 3);
    AddName(table, "ATTRIB_Animated_Walk_Speed", 0);
    AddName(table, "ATTRIB_Animated_Run_Speed", 1);
    AddName(table, "ATTRIB_Lob_Animation_Time", 2);
}
#endif

#ifdef RANGE_BuildVariables
void BuildVariables(AnimationTable* table) {
    Reserve(table, 73);
    AddName(table, "VAR_Normalized_Forward_Speed", 0);
    AddName(table, "VAR_Forward_Speed", 1);
    AddName(table, "VAR_Scaled_Run_Speed", 2);
    AddName(table, "VAR_Scaled_Walk_Speed", 3);
    AddName(table, "VAR_Y_Velocity", 4);
    AddName(table, "VAR_Forward_Velocity", 5);
    AddName(table, "VAR_Land_Type", 6);
    AddName(table, "VAR_Run_Turn_Angle", 7);
    AddName(table, "VAR_Hit_Blend", 8);
    AddName(table, "VAR_LedgeJump_Direction", 9);
    AddName(table, "VAR_Turn_Speed", 10);
    AddName(table, "VAR_StrafeAngle", 11);
    AddName(table, "VAR_Throw_Blend", 12);
    AddName(table, "VAR_SuperSaturated_Blend", 13);
    AddName(table, "VAR_Hit_Direction", 14);
    AddName(table, "VAR_Sketch_Stroke_Length", 15);
    AddName(table, "VAR_RandomNumber", 16);
    AddName(table, "VAR_Mood_Type", 17);
    AddName(table, "VAR_HitReaction_Type", 18);
    AddName(table, "VAR_KBThinner_Blend", 19);
    AddName(table, "VAR_CombatState", 20);
    AddName(table, "VAR_Playback_Speed", 21);
    AddName(table, "VAR_AI_Misc", 22);
    AddName(table, "VAR_AI_Variant", 23);
    AddName(table, "VAR_Cutscene", 24);
    AddName(table, "VAR_Attack_Type", 25);
    AddName(table, "VAR_ChargeAttack_Duration", 26);
    AddName(table, "VAR_Yaw_To_Target", 27);
    AddName(table, "VAR_Attack_Speed", 28);
    AddName(table, "VAR_Inflate", 29);
    AddName(table, "VAR_Kamikaze_Speed", 30);
    AddName(table, "VAR_Cheer_Speed", 31);
    AddName(table, "VAR_Death_Type", 32);
    AddName(table, "VAR_Death_Speed", 33);
    AddName(table, "VAR_Run_Type", 34);
    AddName(table, "VAR_Hover_Blend", 35);
    AddName(table, "VAR_Pull_Choice", 36);
    AddName(table, "VAR_Play_Quick_Turns", 37);
    AddName(table, "VAR_Character_Health", 38);
    AddName(table, "VAR_PlayStyle", 39);
    AddName(table, "VAR_PlayStyleTransition", 40);
    AddName(table, "VAR_PercentageScrapper", 41);
    AddName(table, "VAR_PercentagePaladin", 42);
    AddName(table, "VAR_Walk_Type", 43);
    AddName(table, "VAR_Spawn_Type", 44);
    AddName(table, "VAR_SupportedState", 45);
    AddName(table, "VAR_Reaction_Type", 46);
    AddName(table, "VAR_Docile", 47);
    AddName(table, "VAR_NPC_State", 48);
    AddName(table, "VAR_Throw_Quadrant", 49);
    AddName(table, "VAR_Explode_Blend", 50);
    AddName(table, "VAR_Wander_Speed", 51);
    AddName(table, "VAR_Hindrance_Multiplier", 52);
    AddName(table, "VAR_Slide_Facing", 53);
    AddName(table, "VAR_Slide_Slope", 54);
    AddName(table, "VAR_Direction_Against_Wall", 55);
    AddName(table, "VAR_TurnAnimationPlayback", 56);
    AddName(table, "VAR_Scare_Playback_Rate", 57);
    AddName(table, "VAR_StrafingState", 58);
    AddName(table, "VAR_Dot_Of_Aim_Angle", 59);
    AddName(table, "VAR_MotionState", 60);
    AddName(table, "VAR_PatrolNodeAction_Variant", 61);
    AddName(table, "VAR_Berserk_Blend", 62);
    AddName(table, "VAR_Twist_Angle_Neck", 63);
    AddName(table, "VAR_Twist_Angle_Head", 64);
    AddName(table, "VAR_Forward_Input_Velocity", 65);
    AddName(table, "VAR_Explosion_Type", 66);
    AddName(table, "VAR_Can_See_Player", 67);
    AddName(table, "VAR_Distance_To_Player", 68);
    AddName(table, "VAR_AI_Heading_To_Player_Diff", 69);
    AddName(table, "VAR_Player_Heading_To_AI_Diff", 70);
    AddName(table, "VAR_Blend_Duration", 71);
    AddName(table, "VAR_In_Conversation", 72);
}
#endif

#ifdef RANGE_BuildEvents
void BuildEvents(AnimationTable* table) {
    Reserve(table, 543);
#define ANIMATION_EVENT(id, text) AddName(table, text, id);
    FOR_EACH_ANIMATION_EVENT(ANIMATION_EVENT)
#undef ANIMATION_EVENT
}
#endif
}
