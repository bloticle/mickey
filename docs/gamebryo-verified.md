# Independently checked Gamebryo source

These 23 source files cover 61,920 bytes of retail DOL text with zero
word differences after accounting for compiler relocations. The full retail
link is also checked separately by `python -m tools.compare` and
`python retail.py verify`.

The largest readable units cover pixel conversion, animation interpolation,
pose storage, texture decoding, and mesh data.

| Source | Retail address range | Text bytes |
| --- | ---: | ---: |
| `Code/ThirdParty/Gamebryo/NiMain/NiDevImageConverterCanConvert.cpp` | `804573A8–804596A8` | 8,960 |
| `Code/ThirdParty/Gamebryo/NiMain/NiDevImageConverter.cpp` | `80463D5C–80468988` | 19,500 |
| `Code/ThirdParty/Gamebryo/NiMain/NiDevImageConverterFindClosestPlatform.cpp` | `80460CE0–804617A4` | 2,756 |
| `Code/ThirdParty/Gamebryo/NiAnimation/NiInterpolatorConverter.cpp` | `803EFA38–803F1558` | 6,944 |
| `Code/ThirdParty/Gamebryo/NiMain/NiPixelData.cpp` | `80485150–80485B6C` | 2,588 |
| `Code/ThirdParty/Gamebryo/NiAnimation/NiEulerRotKey.cpp` | `803E4F50–803E5980` | 2,608 |
| `Code/ThirdParty/Gamebryo/NiAnimation/NiPoseBuffer.cpp` | `8040F474–8040FDD0` | 2,396 |
| `Code/ThirdParty/Gamebryo/NiMain/NiTextureCodec.cpp` | `804B9408–804B9D00` | 2,296 |
| `Code/ThirdParty/Gamebryo/NiAnimation/NiRotKey.cpp` | `80413164–80413950` | 2,028 |
| `Code/ThirdParty/Gamebryo/NiMain/NiDDSReader.cpp` | `80450A48–80451124` | 1,756 |
| `Code/ThirdParty/Gamebryo/NiMain/NiTriShapeData.cpp` | `804C0C54–804C12B8` | 1,636 |
| `Code/ThirdParty/Gamebryo/NiMain/NiTriStripsData.cpp` | `804C17DC–804C1D18` | 1,340 |
| `Code/ThirdParty/Gamebryo/NiAnimation/NiPosKey.cpp` | `8040A9FC–8040AE18` | 1,052 |
| `Code/ThirdParty/Gamebryo/NiMain/NiSingleShaderMaterialLibrary.cpp` | `804A350C–804A3928` | 1,052 |
| `Code/ThirdParty/Gamebryo/NiMain/NiStringsExtraData.cpp` | `804B5534–804B5948` | 1,044 |
| `Code/ThirdParty/Gamebryo/NiMain/NiTextureTransform.cpp` | `804BB040–804BB3C0` | 896 |
| `Code/ThirdParty/Gamebryo/NiMain/NiDynamicEffectState.cpp` | `8046A5D0–8046A8E0` | 784 |
| `Code/ThirdParty/Gamebryo/NiAnimation/NiLinRotKey.cpp` | `803F907C–803F933C` | 704 |
| `Code/ThirdParty/Gamebryo/NiMain/NiCompUtility.cpp` | `8044F488–8044F650` | 456 |
| `Code/ThirdParty/Gamebryo/NiMain/NiScreenTexture.cpp` | `80492414–80492578` | 356 |
| `Code/ThirdParty/Gamebryo/NiMain/NiTransform.cpp` | `804C026C–804C0384` | 280 |
| `Code/ThirdParty/Gamebryo/NiMain/NiSyncArgs.cpp` | `804B6264–804B6374` | 272 |
| `Code/ThirdParty/Gamebryo/NiMain/NiRTTI.cpp` | `8048A274–8048A34C` | 216 |

`NiLightDimmerController.cpp` is an additional isolated candidate. Its three
modding-relevant methods cover 584 retail bytes at `803F75A8-803F77F0`. A
Gamebryo 2.6 source compile emits the matching 388-byte `Update`, 172-byte
`UpdateValue`, and 24-byte `GetTargetFloatValue` functions. The first two use
relocation-masked comparison because they call retail RTTI and helper symbols.
The method names and class relationships come from the upstream Gamebryo source
and are independently confirmed by the retail function catalog.

`NiOldAnimationConverter.cpp` includes the version-gated conversion entry point
and recursive scene traversal used to remove obsolete multi-target transform
controllers and visit node children. `Convert` at `80403B94` is 204 bytes and
`RecurseScene` at `80403C60` is 444 bytes. Both compile at the retail sizes and
match with relocation fields masked. The translation unit also emits a
228-byte static initializer matching `80403E1C`, plus a 12-byte `NiObject::GetRTTI`
helper that is outside the three catalogued converter ranges.

`NiPathEvaluator.cpp` implements path-based animation evaluation. Its source
includes cubic path-frame construction, constant-velocity remapping, channel
sampling, scratch-pad initialization, and stream serialization. A focused
compile emits 21 functions matching 2,520 retail bytes. Eight functions match
876 bytes exactly, including `UpdateChannel` (256 bytes at `80404E38`),
`GetChannelScratchPadInfo` (148 bytes at `80404F38`), and the evaluator's key
metadata accessors. The 608-byte `InitChannelScratchPadData` at `80404FCC` and
232-byte `GetTotalPathLength` at `80404D48` match with relocation fields masked.

`NiTransformEvaluator.cpp` evaluates translation, rotation, and scale channels
for scene transforms, with support for key reduction and per-channel scratch
data. Its focused compile matches 16 retail methods totaling 2,892 bytes, with
748 exact bytes. `InitChannelScratchPadData` is a 956-byte relocation-masked
match at `80422C5C`, `GetActiveTimeRange` is 480 bytes at `80423018`, and
`GetChannelScratchPadInfo` is an exact 260-byte match at `80422B58`. The six
key-channel metadata accessors also match exactly.

`NiPathInterpolator.cpp` is the direct interpolator counterpart to the path
evaluator. It exposes path key access, constant-velocity remapping, point and
reference-frame interpolation, and transform output used by animated scene
nodes. A focused compile matches 23 methods totaling 2,904 retail bytes. The
580-byte `Update` at `80406A80`, 388-byte `GetLoc` at `80406EB8`, and 232-byte
`GetTotalPathLength` at `80404D48` use relocation-masked comparisons. The key
channel accessors and transform-support predicates contribute 384 exact bytes.

`NiMorphWeightsController.cpp` exposes morph-target animation control, including
target naming, interpolator creation, pose synchronization, and stream state.
Its focused compile matches 28 methods totaling 3,004 retail bytes. The
interpolator setup methods `CreatePoseEvaluator` (164 bytes at `803FF94C`),
`SynchronizePoseInterpolator` (248 bytes at `803FFA94`), and `CreateBlendInterpolator`
(108 bytes at `803E9E18`) match with relocation fields masked. The controller's
interpolator metadata and modifier-reset methods contribute exact matches.

`NiLookAtEvaluator.cpp` restores the evaluator that aims a transform channel at
another scene object. It includes look-at channel updates, scratch-pad setup,
time-range handling, and serialization. The focused compile matches 13 methods
for 2,240 retail bytes. `UpdateChannel` is an exact 280-byte match at
`803F9A30`, while `GetChannelScratchPadInfo` contributes a 596-byte
relocation-masked match at `803F9B48`. `SetEvalChannelTypes` is another exact
132-byte match at `803FADFC`.

`NiSequenceData.cpp` restores sequence-level animation data management. It
contains text-key timing, evaluator registration, morph-key validation,
scratch-pad sizing, cloning, and stream persistence. A focused compile matches
16 methods totaling 2,840 retail bytes. `GetScratchPadBufferSize` is a 620-byte
relocation-masked match at `80417354`, `VerifyMatchingMorphKeys` is 392 bytes at
`80416F94`, and sequence-file loading contributes a 132-byte match at
`80416724`. Two small helper methods match exactly.

`NiPoseBinding.cpp` maps evaluator identifiers and target names to pose-buffer
handles, which connects sequence evaluators to the animated scene. The focused
compile matches 15 functions totaling 3,448 retail bytes, with 844 exact bytes.
Both `GetBindInfo` overloads are exact matches totaling 668 bytes at
`8040BE58` and `8040BF14`. `ReallocHashTable` adds a 524-byte masked match at
`8040CC1C`, and the binding constructor and lifecycle/stream methods are also
matched.

`NiScratchPad.cpp` manages per-sequence evaluator scratch memory and transfers
its segment outputs into the pose buffer. A focused compile matches ten methods
for 2,384 retail bytes. Its 528-byte `Update` at `80413CCC`, 332-byte
`PrepareForRecycling` at `80413F1C`, and 544-byte constructors at `80413A3C`
match with relocation fields masked. The constructor range is shared by two
overloads with identical emitted bodies.

`NiTransformInterpolator.cpp` implements runtime transform interpolation from
translation, rotation, and scale keys. Its focused compile matches 17 methods
totaling 2,564 retail bytes, with 536 exact bytes. `Update` is a 748-byte
relocation-masked match at `80424124`, and `GetActiveTimeRange` is 480 bytes at
`80423018`. The six key-channel accessors and transform-support predicate
match exactly.

`NiFlipController.cpp` drives texture-frame animation on a target object. It
contains texture attachment and lookup, controller updates, evaluator-based
value updates, and stream persistence. A focused compile matches 22 methods
for 2,300 retail bytes. `Update` is 320 bytes at `803E7C24`, the evaluator
`UpdateValue` path is 244 bytes at `803E7FA0`, and the texture lookup method is
an exact 36-byte match at `803E7BD0`. The larger controller bodies use
relocation-masked comparison.

`NiFloatsExtraDataPoint3Controller.cpp` animates a point-valued extra-data
field, with pose evaluator/interpolator creation and runtime updates. Its
focused compile matches 18 methods totaling 1,848 retail bytes. `Update` is
340 bytes at `803EC068`, `UpdateValue` is 132 bytes at `803EC1BC`, and
`SynchronizePoseInterpolator` is 252 bytes at `803EBE08`, all matched with
relocation fields masked. `InterpolatorIsCorrectType` is an exact 20-byte
match at `8042144C`.

`NiKFMTool.cpp` edits and persists KFM sequence/transition graphs. The recovered
logic includes adding sequence-group entries, collecting chained transition
IDs, loading and saving graph data, and resolving delayed blend durations. Its
focused compile matches 20 functions totaling 4,216 retail bytes. The 924-byte
`GatherChainIDs` at `803F4284`, 844-byte `HandleDelayedBlendsInChains` at
`803F61E0`, and 500-byte `AddSequenceToGroup` at `803F3D40` are useful for
understanding and changing animation transition content. They match with
relocation fields masked. The total includes compiler-emitted container
helpers alongside KFMTool methods.

`NiControllerSequence.cpp` restores the sequence state machine, sequence-time
scaling, text-key scheduling, morph-key correspondence, and blend/morph start
paths. A focused Gamebryo compile emits 28 methods. Nine methods match 2,616
retail bytes, including `ComputeScaledTime` (296 bytes at `803E49D8`),
`FindCorrespondingMorphFrame` (656 bytes at `803E4748`), `GetTimeAt` (464 bytes
at `803E2644`), `VerifyMatchingMorphKeys` (396 bytes at `803E4C74`),
`StartBlend` (300 bytes at `803E44FC`), and `StartMorph` (288 bytes at
`803E4628`). `SetOwner` (40 bytes at `803E389C`) and the sequence pointer
conversion operator (8 bytes at `804B257C`) match exactly. The other seven
matched methods use relocation-masked comparisons.

The focused checker compiles one translation unit and compares its `.text`
against the stated retail range. For example:

```powershell
python tools/check_tu.py Code/ThirdParty/Gamebryo/NiMain/NiDevImageConverter.cpp gamebryo 0x80463D5C 0x80468988
```

`NiDevImageConverterCanConvert.cpp` emits 9,448 compiler text bytes in the
focused check. Its 8,960-byte retail range has zero word differences. The
platform-format unit emits 2,756 text bytes and matches its full range. Its
two jump tables occupy `806D09C0–806D0A38`.

These files were already linked as source in the current build, so this
verification index does not change the project-wide source percentage.
