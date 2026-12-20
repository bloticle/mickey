# Float property defaults

These values come from the [factory constructors](../Code/Engine/Components/FloatFactories.cpp) in the USA Wii REL. A level, prefab or runtime update can override a default. Names preserve retail spelling. An unnamed registration passes null to the string interner.

Each registration installs a descriptor table. Slot 0x0C points to the factory. The factory reads its initial float from .rodata. The offsets below are hexadecimal and relative to the indicated REL section. Values are rounded to seven significant digits for display.

Regenerate with `python -m tools.float_properties` using the verified retail REL and [factory bindings](../config/float_factories.json).

Groups use the unique component identifier referenced before the first factory registration in each function. Each heading gives the corresponding registration function and string offset.

## DeathRewardComponent

Registration function at .text+0x748C8, identifier at .rodata+0x68F6.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `DynamicRewardLifetime` | 20 | 74E40 | 2CD8 | 69A5 | 12EA4C |
| `DynamicRewardPendingTime` | 1.3 | 74F00 | 2CB0 | 69BB | 12EAC0 |
| `RewardAttractDistance` | -1 | 74FC0 | 2C88 | 69D4 | 12EB34 |
| `DynamicRewardTenETicketPercentage` | 3 | 758C0 | 2AA8 | 6ABB | 12F390 |
| `DynamicRewardThirtyETicketPercentage` | 0.25 | 75980 | 2A80 | 6ADD | 12F404 |

## GuardianControllerComponent

Registration function at .text+0x78274, identifier at .rodata+0x6BA3.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `DelayBeforeMovement` | 1 | 78590 | 2320 | 6C14 | 12F660 |
| `MaxMovementSpeed` | 30 | 78650 | 22F8 | 6C28 | 12F6D4 |
| `TeleportDistance` | 100 | 78710 | 22D0 | 6C39 | 12F748 |

## MickeyPlayerControllerComponent

Registration function at .text+0x86D74, identifier at .rodata+0x76EB.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Aim Angle` | 45 | 87014 | 8770 | 774E | 12A588 |

## MickeyPlayerMotionControllerComponent

Registration function at .text+0x92F1C, identifier at .rodata+0x80AA.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Stomp Height` | 3 | 93048 | 6690 | 80F5 | 12C6E0 |
| `DistanceAboveGroundForStomp` | 0.2 | 93104 | 6668 | 8102 | 12C754 |
| `DoubleJumpAddedHeight` | 2 | 93284 | 6618 | 812C | 12C834 |
| `NewDoubleJumpHeight` | 4 | 93344 | 65F0 | 8142 | 12C8A8 |
| `MinDistAboveGroundForDoubleJump` | 1.2 | 93404 | 65A0 | 8156 | 12C990 |
| `MaxDistAboveGroundForJump` | 0.125 | 934C4 | 6578 | 8176 | 12CA04 |
| `NewDoubleJumpDownSpeed` | 20 | 93584 | 65C8 | 8190 | 12C91C |
| `DoubleJumpInkProjectileSpeed` | 20 | 93704 | 6528 | 81BF | 12CAD0 |
| `ThinnerJumpDonutRadius` | 1 | 93944 | 64B0 | 8205 | 12CBF4 |
| `ThinnerJumpDonutThickness` | 0.35 | 93A04 | 6488 | 821C | 12CC68 |
| `LedgeGrabHeight` | 0.75 | 93B84 | 6438 | 8244 | 12CD34 |
| `LedgeGrabTranslateSpeed` | 10 | 93C44 | 6410 | 8254 | 12CDA8 |
| `LedgeGrabMaxGrabDistance` | 0.8 | 93D04 | 63E8 | 826C | 12CE1C |
| `LedgeGrabMaxSaveDistance` | 2 | 93DC4 | 63C0 | 8285 | 12CE90 |
| `LedgeGrabMaxSaveDistanceLeftAndRight` | 2 | 93E84 | 6398 | 829E | 12CF04 |
| `LedgeGrabMaxVelocityToCheckBackwards` | 4 | 93F44 | 6370 | 82C3 | 12CF78 |
| `LedgeGrabMinDistanceOffGround` | 1.5 | 94004 | 6348 | 82E8 | 12CFEC |
| `SkidTime` | 0.2 | 946C4 | 61E0 | 83C8 | 12D320 |
| `SkidMaxInput` | 0.01 | 94784 | 61B8 | 83D1 | 12D394 |
| `SkidMinSpeed` | 0.8 | 94844 | 6190 | 83DE | 12D408 |
| `SkidTimeToCheck` | 0.09999 | 94904 | 6168 | 83EB | 12D47C |
| `The180MinInput` | 0.225 | 949C4 | 6140 | 83FB | 12D4F0 |
| `The180TimeToCheck` | 0.1 | 94A84 | 6118 | 840A | 12D564 |
| `The180Time` | 0.39999 | 94B44 | 60F0 | 841C | 12D5D8 |
| `The180MinSpeed` | 0.2 | 94C04 | 60C8 | 8427 | 12D64C |
| `The180MinTimeBetween180s` | 0.09999 | 94D84 | 6078 | 8443 | 12D718 |
| `The180DecelRate` | 12 | 94E44 | 6050 | 845C | 12D78C |
| `The180OrSkidMinTimeOnGround` | 0.09999 | 94F04 | 6028 | 846C | 12D800 |
| `SlidingTimeForAnimation` | 0.09999 | 94FC4 | 6000 | 8488 | 12D874 |
| `SlidingMinDownSpeed` | 1 | 95084 | 5FD8 | 84A0 | 12D8E8 |
| `PushingMaxAngle` | 45 | 95144 | 5FB0 | 84B4 | 12D95C |
| `PushingMaxSpeed` | 0.95 | 95204 | 5F88 | 84C4 | 12D9D0 |
| `PushingTimeForAnimation` | 0.099999 | 952C4 | 5F60 | 84D4 | 12DA44 |
| `PushingMinDesiredSpeed` | 1e-05 | 95384 | 5F38 | 84EC | 12DAB8 |

## AIBrainComponent

Registration function at .text+0x2DCA08, identifier at .rodata+0x1B22C.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `AttackSlotWaitDistance` | 8 | 2DD31C | 1FDD8 | 1B306 | 33268C |
| `AttackSlotAttackDistance` | 8 | 2DD3DC | 1FDB0 | 1B31D | 332700 |

## AIPathDatabaseComponent

Registration function at .text+0x2E250C, identifier at .rodata+0x1B6BE.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `PathData Pitch Value` | 0.5 | 2E2684 | 1D9A0 | 1B6EC | 333F8C |

## AmmoRechargeComponent

Registration function at .text+0x2E2F64, identifier at .rodata+0x1B79B.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `PaintRechargeRate` | 0.5 | 2E3334 | 1D4C8 | 1B7E5 | 334330 |
| `ThinnerRechargeRate` | 0.5 | 2E33F4 | 1D4A0 | 1B7F7 | 3343A4 |
| `PaintRechargeMax` | 10 | 2E34B4 | 1D478 | 1B80B | 334418 |
| `ThinnerRechargeMax` | 10 | 2E3574 | 1D450 | 1B81C | 33448C |
| `PaintRechargeWait` | 1 | 2E3634 | 1D428 | 1B82F | 334500 |
| `ThinnerRechargeWait` | 1 | 2E36F4 | 1D400 | 1B841 | 334574 |
| `PaintPenaltyAmount` | 1 | 2E37B4 | 1D3D8 | 1B855 | 3345E8 |
| `ThinnerPenaltyAmount` | 1 | 2E3874 | 1D3B0 | 1B868 | 33465C |
| `PaintPenaltyWait` | 0.5 | 2E3934 | 1D388 | 1B87D | 3346D0 |
| `ThinnerPenaltyWait` | 0.5 | 2E39F4 | 1D360 | 1B88E | 334744 |

## BasicMotionControllerComponent

Registration function at .text+0x301878, identifier at .rodata+0x1FA97.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Max Move Speed` | 6 | 30194C | 1ABD0 | 1F8B7 | 3361AC |
| `Jump Height` | 2 | 301A20 | 1ABA8 | 1FAB6 | 336228 |
| `Character Gravity Down` | -30 | 301C70 | 1AB30 | 1FAEE | 33634C |
| `Character Gravity Up` | -30 | 301D30 | 1AB08 | 1FB05 | 3363C0 |
| `Max Air Speed` | 6 | 301E08 | 1AAE0 | 1FB1A | 33643C |
| `AirLeftRightAccel` | 20 | 301EC8 | 1AAB8 | 1FB28 | 3364B0 |
| `AirControlAccel` | 20 | 301F88 | 1AA90 | 1FB3A | 336524 |
| `GroundControlAccel` | 5 | 302048 | 1AA68 | 1FB4A | 336598 |
| `GroundControlAccelStop` | 15 | 302108 | 1AA40 | 1FB5D | 336614 |
| `DamagedLeapGravity` | 35 | 302288 | 1A9F0 | 1FB84 | 3366FC |
| `DamagedLeapStunTime` | 1.5 | 302348 | 1A9C8 | 1FB97 | 336770 |
| `KnockbackUpAngle` | 30 | 302408 | 1A9A0 | 1FBAB | 3367E4 |
| `KnockbackFriction` | 0.9 | 3024C8 | 1A978 | 1FBBC | 336858 |
| `KnockbackMaxStim` | 5 | 302588 | 1A950 | 1FBCE | 3368CC |
| `MinDeathFallSpeed` | 45 | 302708 | 1A900 | 1FBEA | 336998 |
| `MinHardFallSpeed` | 25 | 3027C8 | 1A8D8 | 1FBFC | 336A0C |
| `MinNormalFallSpeed` | 15 | 302888 | 1A8B0 | 1FC0D | 336A80 |
| `DamagedLeapLaunchSpeed` | 20 | 302BA0 | 1A810 | 1FC5F | 336C04 |
| `DamagedLeapMaxAirSpeed` | 6 | 302C60 | 1A7E8 | 1FC76 | 336C78 |
| `DamagedLeapAirAccel` | 12 | 302D20 | 1A7C0 | 1FC8D | 336CEC |
| `MaxRelevantDistanceOffGround` | 5 | 302EB0 | 1A770 | 1FCB2 | 336DB8 |
| `InputLinearVelocity` | 2 | 303070 | 1A720 | 1FCDF | 336E94 |
| `InputLengthVelocity` | 1 | 303148 | 1A6F8 | 1FCF3 | 336F10 |
| `InputRotationVelocity` | 6.28 | 303220 | 1A6D0 | 1FD07 | 336F8C |
| `AirTurnRate` | 4 | 303550 | 1A630 | 1FD59 | 337118 |
| `SpeedToStartAutoSlidingOnLedges` | 0.0001 | 303610 | 1A608 | 1FD65 | 33718C |
| `SlowStimHindranceSFXMultiplier` | -1 | 303868 | 1A590 | 1FDC1 | 3372B8 |
| `SlowStimHindranceFXStartingValue` | -1 | 303928 | 1A568 | 1FDE0 | 33732C |
| `SlowStimHindranceFXEndingValue` | -1 | 3039E8 | 1A540 | 1FE01 | 3373A0 |
| `TerminalSpeed` | -40 | 303AA8 | 1A518 | 1FE20 | 337414 |

## BeamComponent

Registration function at .text+0x30E424, identifier at .rodata+0x202BC.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `BeamMaxLength` | 20 | 30E674 | 1A028 | 202E4 | 337844 |
| `BeamWidth` | 1 | 30E734 | 1A000 | 202F2 | 3378B8 |
| `BeamTextureDensity` | 1 | 30E7F4 | 19FD8 | 202FC | 33792C |
| `BeamRaycastStart` | 0.5 | 30EA54 | 19F60 | 20330 | 337A50 |
| `BeamExtendAmount` | 0 | 30EB14 | 19F38 | 20341 | 337AC4 |

## JPSSceneGraphComponent

Registration function at .text+0x34EA9C, identifier at .rodata+0x21FD0.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `SketchOpacity` | -1 | 34F75C | 2D718 | 22147 | 39B864 |

## JPSTransformationComponent

Registration function at .text+0x351F34, identifier at .rodata+0x221D9.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| *Unnamed* | 1 | 3521F8 | 2E1D0 | — | 39AE20 |
| *Unnamed* | 1 | 352438 | 2E158 | — | 39AF5C |

## LODComponent

Registration function at .text+0x3576E8, identifier at .rodata+0x2246E.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `LowLODUpdateFrequency` | 1 | 357894 | 2DCD0 | 2248E | 39B288 |

## PaintThinnerCounterComponent

Registration function at .text+0x362088, identifier at .rodata+0x22CA2.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `ToonPercentThreshold` | 0.4 | 362620 | 281A8 | 22D22 | 39E7D8 |
| `EffectThreshold` | 1 | 3626E0 | 28180 | 22D37 | 39E84C |

## PatrolNodeComponent

Registration function at .text+0x36BCC0, identifier at .rodata+0x233B9.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `GotoTolerance` | 1 | 36C77C | 26EE0 | 2349B | 39F530 |

## PhysicsRigidBodyComponent

Registration function at .text+0x37B7E4, identifier at .rodata+0x23D27.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Friction` | -1 | 37BDB4 | 2B6B0 | 23D7E | 39CDD8 |
| `Restitution` | -1 | 37BE74 | 2B688 | 23D87 | 39CE4C |

## RenderSceneEffectsComponent

Registration function at .text+0x3AFE70, identifier at .rodata+0x24F65.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Range` | 100 | 3B0490 | 3A8E8 | 24FEF | 3E3DB8 |
| `InterpolateTime` | 2 | 3B0550 | 3A8C0 | 24FF5 | 3E3E2C |

## TargetableComponent

Registration function at .text+0x3C74CC, identifier at .rodata+0x25CAB.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Target Value` | 1 | 3C75A0 | 36818 | 25CCA | 3E6628 |

## TeamComponent

Registration function at .text+0x3C8364, identifier at .rodata+0x25CF9.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `ThreatAmount` | 10 | 3C86B0 | 3B128 | 25D2C | 3E39A4 |

## VulnerabilityComponent

Registration function at .text+0x3D5C28, identifier at .rodata+0x264E9.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `_ExtraDamageFromNonPlayer` | 1 | 3D7688 | 33DC0 | 267DF | 3E8594 |

## WeaponComponent

Registration function at .text+0x3D8B74, identifier at .rodata+0x26832.

| Property | Default | Registration .text | Descriptor .data | Name .rodata | Factory .text |
| --- | ---: | ---: | ---: | ---: | ---: |
| `WeaponMaxAngle` | 360 | 3D90B0 | 35B20 | 268BC | 3E6DE4 |
| `Weapon Windup Idle Time` | -1 | 3D9790 | 359B8 | 2698F | 3E712C |
