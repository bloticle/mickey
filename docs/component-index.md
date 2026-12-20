# Gameplay component name references

53 of 64 queued names have verified address calculations in the retail SEME4Q REL. The names are candidate labels. A reference alone does not establish the enclosing function’s class or source file.

Run `python tools/component_index.py` to regenerate. The script uses the worker queue when present and otherwise reuses the names in this table. All offsets are hexadecimal and relative to their respective sections. Each verified row follows a matching self-relocated HA/LO pair to section 2 and an exact NUL-delimited string. The final addi is omitted for a direct reference. The table shows the first observed calculation and the number of supported sites. The scan stops at branches, unknown instructions and register overwrites. Unresolved rows may still have other references.

| Worker | Candidate | Evidence | .text lis / addi / final addi | .rodata base → literal | Sites |
|---|---|---|---|---|---:|
| 01 | PlayerPickupComponent | Verified address | 38863C / 388644 / 388648 | 21628 → 24497 | 1 |
| 02 | BasicPlayerControllerComponent | Verified address | 30CD3C / 30CD44 / 30CD48 | 1A814 → 201CE | 1 |
| 03 | MickeyPlayerControllerComponent | Verified address | 086DC4 / 086DCC / 086DD0 | 00780 → 076EB | 1 |
| 04 | MickeyPlayerMotionControllerComponent | Verified address | 092F78 / 092F80 / 092F84 | 00780 → 080AA | 1 |
| 05 | Brush | Verified address | 0928DC / 0928E0 / 0928E4 | 00780 → 08060 | 3 |
| 06 | GuardianControllerComponent | Verified address | 078298 / 0782A0 / 0782B4 | 00780 → 06BA3 | 2 |
| 07 | GuardianHintComponent | Verified address | 07EFFC / 07F004 / 07F018 | 00780 → 071C6 | 2 |
| 08 | GuardianManagerComponent | Verified address | 08043C / 080444 / 080458 | 00780 → 072CE | 1 |
| 09 | AIBehavior | Tentative | Unresolved | No exact literal | 0 |
| 10 | AIBrainComponent | Verified address | 2DCA34 / 2DCA3C / 2DCA50 | 1A814 → 1B22C | 2 |
| 11 | AIHintComponent | Verified address | 2E0A54 / 2E0A5C / 2E0A60 | 1A814 → 1B5A0 | 1 |
| 12 | AISensor | Tentative | Unresolved | No exact literal | 0 |
| 13 | AttractAISensor | Tentative | Unresolved | 0ED01 | 0 |
| 14 | BasicAIControllerComponent | Verified address | 2FF0BC / 2FF0C4 / 2FF0C8 | 1A814 → 1F89C | 1 |
| 15 | CameraControlPointComponent | Verified address | 1E1674 / 1E1678 / 1E167C | 115AC → 14365 | 2 |
| 16 | CameraController | Tentative | Unresolved | No exact literal | 0 |
| 17 | CameraOverrideComponent | Verified address | 06ACF0 / 06ACF8 / 06ACFC | 00780 → 0604D | 1 |
| 18 | JPSCameraComponent | Verified address | 3465D0 / 3465D8 / 3465DC | 21628 → 21A36 | 2 |
| 19 | MickeyCameraController | Tentative | Unresolved | No exact literal | 0 |
| 20 | ProjectileComponent | Verified address | 38C5B8 / 38C5C0 / 38C5D4 | 21628 → 246F5 | 2 |
| 21 | CharacterRigidBody | Tentative | Unresolved | No exact literal | 0 |
| 22 | PhysicsRigidBodyCharacterComponent | Verified address | 378748 / 378750 / 378754 | 21628 → 23ADC | 3 |
| 23 | ArsenalComponent | Verified address | 2F94F4 / 2F94FC / 2F9500 | 1A814 → 1F4EA | 1 |
| 24 | AttackBehavior | Tentative | Unresolved | No exact literal | 0 |
| 25 | AttractRepelComponent | Verified address | 2FB880 / 2FB888 / 2FB89C | 1A814 → 1F5D7 | 2 |
| 26 | BasicMotionControllerComponent | Verified address | 3018D4 / 3018DC / 3018E0 | 1A814 → 1FA97 | 1 |
| 27 | BeamComponent | Verified address | 30E480 / 30E488 / 30E48C | 1A814 → 202BC | 1 |
| 28 | ConversationComponent | Verified address | 313358 / 313360 / 313364 | 1A814 → 2054A | 1 |
| 29 | Cursor3DComponent | Verified address | 0714CC / 0714D4 / 0714D8 | 00780 → 066BE | 1 |
| 30 | DeathRewardComponent | Verified address | 07492C / 074934 / 074938 | 00780 → 068F6 | 1 |
| 31 | ExplodeComponent | Verified address | 319CDC / 319CE4 / 319CE8 | 1A814 → 20AC7 | 1 |
| 32 | GameEventsComponent | Verified address | 31D308 / 31D310 / 31D314 | 1A814 → 20CC5 | 1 |
| 33 | HealthComponent | Verified address | 3214FC / 321504 / 321518 | 1A814 → 20EC4 | 2 |
| 34 | LifetimeComponent | Verified address | 3585F0 / 3585F8 / 3585FC | 21628 → 224D6 | 1 |
| 35 | LogicCounterComponent | Verified address | 35D598 / 35D5A0 / 35D5A4 | 21628 → 2286F | 1 |
| 36 | LogicTimerComponent | Verified address | 360190 / 360198 / 36019C | 21628 → 22AAC | 1 |
| 37 | MeleeAttackBehavior | Tentative | Unresolved | No exact literal | 0 |
| 38 | MickeyPlaystyleManager | Tentative | Unresolved | No exact literal | 0 |
| 39 | MoodComponent | Verified address | 09CDC8 / 09CDD0 / 09CDD4 | 00780 → 0865B | 1 |
| 40 | OutlinableHealthComponent | Tentative | Unresolved | 088C6 | 0 |
| 41 | PathVolumeComponent | Verified address | 36B3EC / 36B3F4 / 36B3F8 | 21628 → 23364 | 2 |
| 42 | PatrolNodeComponent | Verified address | 36BD18 / 36BD20 / 36BD24 | 21628 → 233B9 | 1 |
| 43 | PhysicsForceComponent | Verified address | 36FB5C / 36FB64 / 36FB68 | 21628 → 23687 | 1 |
| 44 | PhysicsStimulusComponent | Verified address | 386E00 / 386E08 / 386E0C | 21628 → 24384 | 1 |
| 45 | PressurePlateComponent | Verified address | 38AAC8 / 38AAD0 / 38AAD4 | 21628 → 245CC | 1 |
| 46 | RadialEffectComponent | Verified address | 3ADAA0 / 3ADAA8 / 3ADAAC | 24A38 → 24DE7 | 1 |
| 47 | RotatorComponent | Verified address | 3B1B1C / 3B1B24 / 3B1B28 | 24A38 → 2511A | 1 |
| 48 | ShooterComponent | Verified address | 3B5E9C / 3B5EA4 / 3B5EA8 | 24A38 → 2539B | 1 |
| 49 | SplineFollowerComponent | Verified address | 3BA73C / 3BA744 / 3BA748 | 24A38 → 25631 | 1 |
| 50 | SplineTrackerComponent | Verified address | 3C1CCC / 3C1CD4 / 3C1CD8 | 24A38 → 259BF | 1 |
| 51 | StatusComponent | Verified address | 3C5050 / 3C5058 / 3C505C | 24A38 → 25ADB | 1 |
| 52 | StimulusReflectComponent | Verified address | 3C5400 / 3C5408 / 3C541C | 24A38 → 25AF5 | 1 |
| 53 | StimulusSpawnerComponent | Tentative | Unresolved | 0890C | 0 |
| 54 | StunRadiusComponent | Verified address | 3C6AA0 / 3C6AA8 / 3C6ABC | 24A38 → 25C6B | 2 |
| 55 | TargetableComponent | Verified address | 3C74F4 / 3C74FC / 3C7510 | 24A38 → 25CAB | 1 |
| 56 | TeamComponent | Verified address | 3C8390 / 3C8398 / 3C83AC | 24A38 → 25CF9 | 2 |
| 57 | TemplateSpawnerComponent | Verified address | 3CA058 / 3CA060 / 3CA064 | 24A38 → 25EB9 | 1 |
| 58 | TriggerDamageComponent | Verified address | 3CCACC / 3CCAD4 / 3CCAD8 | 24A38 → 26077 | 1 |
| 59 | TriggerPlaneComponent | Verified address | 3CE1E4 / 3CE1EC / 3CE1F0 | 24A38 → 26150 | 1 |
| 60 | TriggerVolumeComponent | Verified address | 3CF4E0 / 3CF4E8 / 3CF4EC | 24A38 → 26206 | 1 |
| 61 | UsableComponent | Verified address | 3D3D00 / 3D3D08 / 3D3D0C | 24A38 → 26435 | 2 |
| 62 | VulnerabilityComponent | Verified address | 3D5C54 / 3D5C5C / 3D5C70 | 24A38 → 264E9 | 2 |
| 63 | WeaponComponent | Verified address | 3D8BC4 / 3D8BCC / 3D8BD0 | 24A38 → 26832 | 1 |
| 64 | ScriptComponent | Verified address | 3B3A84 / 3B3A8C / 3B3A90 | 24A38 → 25223 | 1 |
