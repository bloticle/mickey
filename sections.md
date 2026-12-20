# Retail section inventory

Counts cover linked source ranges in the mixed build. Eight bytes of DOL zero-initialized arena state are excluded from file totals. The REL exception index remains unrecovered. Offsets and addresses are hexadecimal. BSS occupies no file bytes.

**167,752 of 14,124,120 file bytes** are attributed to linked source (1.1877%). Both binaries still depend on retail objects.

| Target | Recovered | Remaining |
|---|---:|---:|
| sys/main.dol | 2,100 | 7,316,396 |
| files/MickeyF213923.213924.rel | 165,652 | 6,639,972 |

Named source files account for 16,140 REL code bytes. Repeated destructor implementations account for another 147,688 bytes. Their class identities remain provisional.

## Named REL source ranges

| Source | Code bytes |
|---|---:|
| [JPSGeneralEntity.cpp](Code/Engine/Entities/JPSGeneralEntity.cpp) | 6,932 |
| [CameraController.cpp](Code/Game/SceneApp/CameraController.cpp) | 1,520 |
| [PaintThinnerCounterComponent.cpp](Code/Engine/Components/PaintThinnerCounterComponent.cpp) | 1,464 |
| [Archive.cpp](Code/Engine/Archive.cpp) | 784 |
| [MickeyPlayerMotionHeights.cpp](Code/Engine/Components/MickeyPlayerMotionHeights.cpp) | 640 |
| [Brush.cpp](Code/Game/SceneApp/Brush.cpp) | 632 |
| [BrushRelease.cpp](Code/Game/SceneApp/BrushRelease.cpp) | 580 |
| [JPSGeneralEntityTime.cpp](Code/Engine/Entities/JPSGeneralEntityTime.cpp) | 564 |
| [PlayerPickupTarget.cpp](Code/Engine/Components/PlayerPickupTarget.cpp) | 456 |
| [BrushStop.cpp](Code/Game/SceneApp/BrushStop.cpp) | 360 |
| [BrushStreams.cpp](Code/Game/SceneApp/BrushStreams.cpp) | 328 |
| [BrushCursor.cpp](Code/Game/SceneApp/BrushCursor.cpp) | 312 |
| [GuardianManagerComponent.cpp](Code/Engine/Components/GuardianManagerComponent.cpp) | 308 |
| [BrushStreamSetup.cpp](Code/Game/SceneApp/BrushStreamSetup.cpp) | 284 |
| [BrushClone.cpp](Code/Game/SceneApp/BrushClone.cpp) | 236 |
| [BrushContext.cpp](Code/Game/SceneApp/BrushContext.cpp) | 172 |
| [GuardianManagerIdle.cpp](Code/Engine/Components/GuardianManagerIdle.cpp) | 156 |
| [MickeyPlayerMotionStop.cpp](Code/Engine/Components/MickeyPlayerMotionStop.cpp) | 148 |
| [MickeyPlayerMotionControllerComponent.cpp](Code/Engine/Components/MickeyPlayerMotionControllerComponent.cpp) | 128 |
| [CameraOverrideComponent.cpp](Code/Engine/Components/CameraOverrideComponent.cpp) | 72 |
| [PlayerPickupComponent.cpp](Code/Engine/Components/PlayerPickupComponent.cpp) | 64 |

## files/MickeyF213923.213924.rel

| Region | File offset | Address | Bytes | Recovered |
|---|---:|---:|---:|---:|
| header + table | 00000000 |  | 324 | 0 |
| section 1 (code) | 00000144 |  | 4899484 | 165640 |
| section 2 | 004AC3E0 |  | 170712 | 0 |
| section 3 | 004D5EB8 |  | 276 | 4 |
| section 4 | 004D5FCC |  | 12 | 8 |
| section 7 | 004D5FD8 |  | 309600 | 0 |
| section 8 |  |  | 461836 | 0 |
| imports | 00521938 |  | 16 | 0 |
| relocations | 00521948 |  | 1425200 | 0 |

## sys/main.dol

| Region | File offset | Address | Bytes | Recovered |
|---|---:|---:|---:|---:|
| header | 00000000 |  | 256 | 0 |
| slot 0 | 00000100 | 80004000 | 10048 | 228 |
| slot 1 | 00002840 | 80006AE0 | 6568640 | 1848 |
| slot 7 | 00646300 | 80006740 | 384 | 0 |
| slot 8 | 00646480 | 800068C0 | 544 | 0 |
| slot 9 | 006466A0 | 8064A5A0 | 3424 | 4 |
| slot 10 | 00647400 | 8064B300 | 32 | 8 |
| slot 11 | 00647420 | 8064B340 | 342112 | 0 |
| slot 12 | 0069AC80 | 8069EBA0 | 383360 | 0 |
| slot 13 | 006F8600 | 806FC520 | 3264 | 12 |
| slot 14 | 006F92C0 | 806FDB60 | 6432 | 0 |
| BSS range |  | 806FD1E0 | 871544 | 0 |
