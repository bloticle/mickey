# Retail behavior names

Run `python -m tools.behavior_names` with the extracted USA revision 0 module. Each row links an interned string to two accessors and a dispatch table. The entry at table offset 0x30 points to the second accessor. The two accessors and the initializer reference the same storage.

Offsets are hexadecimal and relative to the indicated REL section. A name identifies a behavior. Its remaining methods may still be unrecovered.

The settings column follows the function pointer at table offset 0x10. Links open the corresponding loader where its source has been recovered.

| Name | Literal (.rodata) | First accessor (.text) | Dispatch table (.data) | Settings (.text) |
| --- | ---: | ---: | ---: | --- |
| AlarmResponse | 1257F | 19D00C | 14014 | [LoadAlarm](../Code/Game/AI/BehaviorSettings.cpp#L27) |
| AnvilDamageReaction | 5869 | 5A444 | 475C | [LoadHideReaction](../Code/Game/AI/EnemySettings.cpp#L319) |
| AttackAttraction | 125C7 | 19D774 | 13EC0 | [LoadAttackMove](../Code/Game/AI/BehaviorSettings.cpp#L47) |
| BeetleworxCannonBerserk | 4AE5 | 3EB28 | 5324 | [LoadBerserk](../Code/Game/AI/EnemySettings.cpp#L41) |
| BeetleworxCannonPaintThin | 4D29 | 42C50 | 5280 | [LoadPaintThin](../Code/Game/AI/BlotlingSettings.cpp#L39) |
| BeetleworxCannonRangedAttack | 4DD7 | 44410 | 3CD0 | [LoadFiringPattern](../Code/Game/AI/EnemySettings.cpp#L99) |
| BeetleworxCannonScare | 509B | 47AC8 | 3D88 | [LoadScare](../Code/Game/AI/EnemySettings.cpp#L144) |
| BeetleworxCrawlerSpin | 50CD | 4844C | 51DC | [LoadCrawlerSpin](../Code/Game/AI/EnemySettings.cpp#L173) |
| BeetleworxCrawlerVulnerable | 5314 | 4BEF0 | 5138 | [LoadVulnerable](../Code/Game/AI/EnemySettings.cpp#L220) |
| BeetleworxFodderKnockback | 5387 | 4E218 | 50B8 | 4E3F8 |
| BeetleworxFodderVulnerable | 53C8 | 4EB24 | 503C | 4ED98 |
| BeetleworxMeleeThinnedAttack | 5480 | 50648 | 4F98 | [LoadThinned](../Code/Game/AI/EnemySettings.cpp#L243) |
| BeetleworxShared | 550A | 52510 | 4F34 | 527A4 |
| BlotTentacleForcedRetraction | 5E0B | 65E04 | 447C | 12E4F4 |
| BlotTentacleReachOut | 5E47 | 6659C | 4418 | [LoadTentacleReach](../Code/Game/AI/BlotlingSettings.cpp#L144) |
| BlotTentacleSweep | 5EEC | 674E8 | 43B4 | [LoadSweepArc](../Code/Game/AI/EnemySettings.cpp#L373) |
| BunnyChildrenFat | 5567 | 52C00 | 4ED0 | [LoadFat](../Code/Game/AI/BlotlingSettings.cpp#L62) |
| BunnyChildrenFleeMickey | 5580 | 5321C | 4E6C | [LoadFlee](../Code/Game/AI/EnemySettings.cpp#L273) |
| BunnyChildrenHinderMovement | 559D | 53850 | 4E08 | [LoadCarry](../Code/Game/AI/BlotlingSettings.cpp#L81) |
| BunnyChildrenSpatterMeld | 5657 | 55704 | 4DA4 | [LoadMeld](../Code/Game/AI/BlotlingSettings.cpp#L101) |
| BunnyChildrenWatchAttraction | 56A6 | 569A4 | 4D40 | [LoadAttraction](../Code/Game/AI/BehaviorSettings.cpp#L375) |
| ChargeAttack | 126FB | 19F58C | 143A0 | [LoadCharge](../Code/Game/AI/BehaviorSettings.cpp#L85) |
| ChaseTarget | 128A2 | 1A2168 | 14A78 | [LoadChase](../Code/Game/AI/BehaviorSettings.cpp#L138) |
| CombatCooldown | 129C7 | 1A41A8 | 142D8 | 1A45C0 |
| CombatStateChange | 12A87 | 1A62D4 | 1433C | 1A65C0 |
| Conversation | 13130 | 1B63B0 | 13C68 | [LoadPlayerReaction](../Code/Game/AI/BehaviorSettings.cpp#L399) |
| Death | 12B17 | 1A70FC | 14A10 | 12E4F4 |
| ElectroStunned | 12B23 | 1A7AF0 | 13E5C | [LoadStun](../Code/Game/AI/BehaviorSettings.cpp#L158) |
| Explode | 12B3F | 1A8114 | 14210 | [LoadRepel](../Code/Game/AI/BehaviorSettings.cpp#L170) |
| FindTreasure | 12B53 | 1A8984 | 13FB0 | [LoadTreasure](../Code/Game/AI/BehaviorSettings.cpp#L183) |
| Follow | 13221 | 1B7BB4 | 13C04 | [LoadFollow](../Code/Game/AI/BehaviorSettings.cpp#L414) |
| GetBackOnMesh | 12B82 | 1A9128 | 13DF8 | 1A9300 |
| GremlinPlaceOrRemoveItem | 4A8F | 3D7E8 | 4350 | 3DA18 |
| InAir | 12C04 | 1AA438 | 148D8 | [LoadAirborne](../Code/Game/AI/BehaviorSettings.cpp#L207) |
| KnockBack | 12BFA | 1AA2CC | 14940 | 1AA6F4 |
| KnockbackDamageReaction | 583E | 5A0FC | 486C | [LoadStimReaction](../Code/Game/AI/EnemySettings.cpp#L295) |
| MeleeAttack | 12B90 | 1A9638 | 144E0 | [LoadMelee](../Code/Game/AI/BehaviorSettings.cpp#L192) |
| MeleeSpatterChaseTarget | 5B7E | 5FA38 | 41A8 | [LoadChase](../Code/Game/AI/BehaviorSettings.cpp#L138) |
| MeleeSpatterCombatStateChange | 5B96 | 5FEB4 | 420C | 1A65C0 |
| NPCNoticeMickey | 5F4D | 68028 | 3C6C | [LoadMoodRange](../Code/Game/AI/EnemySettings.cpp#L393) |
| NPCPuddle | 5FA2 | 68B7C | 3C08 | 12E4F4 |
| PaintDamageReaction | 57FD | 59804 | 49E0 | [LoadStimReaction](../Code/Game/AI/EnemySettings.cpp#L295) |
| Patrol | 12C72 | 1AB584 | 14148 | [LoadPatrol](../Code/Game/AI/BehaviorSettings.cpp#L220) |
| Paused | 13258 | 1B84E8 | 13B3C | 12E4F4 |
| PhysicalDamageReaction | 5827 | 59F5C | 48E8 | [LoadStimReaction](../Code/Game/AI/EnemySettings.cpp#L295) |
| PlayingCardSuitSetup | 58BA | 5B8F0 | 42EC | 5BB10 |
| RangedAttack | 12CA5 | 1ACAC0 | 14448 | [LoadRangedAttack](../Code/Game/AI/BehaviorSettings.cpp#L227) |
| Repelled | 12D1C | 1AD8D8 | 146C0 | 1ADB10 |
| RobotArmGeneral | 5983 | 5C890 | 3BA4 | [LoadSweep](../Code/Game/AI/BlotlingSettings.cpp#L347) |
| RunHome | 12D7B | 1AE534 | 145F8 | [LoadRunHome](../Code/Game/AI/BehaviorSettings.cpp#L245) |
| ScriptedIdle | 1325F | 1B8768 | 13CCC | 12E4F4 |
| ScriptedMove | 1326C | 1B8A04 | 13D30 | 12E4F4 |
| Sleep | 12DBC | 1AEB20 | 14078 | [LoadSleep](../Code/Game/AI/BehaviorSettings.cpp#L265) |
| SpatterCheer | 5BB4 | 601FC | 4288 | 12E4F4 |
| Spawn | 12E32 | 1AF418 | 141AC | [LoadSpawn](../Code/Game/AI/BehaviorSettings.cpp#L284) |
| SpinDamageReaction | 5856 | 5A2A4 | 47F0 | [LoadStimReaction](../Code/Game/AI/EnemySettings.cpp#L295) |
| SplinePatrol | 12E49 | 1AF884 | 140E4 | [LoadSplinePatrol](../Code/Game/AI/BehaviorSettings.cpp#L299) |
| StandIdle | 12EAC | 1B0D6C | 147A0 | 12E4F4 |
| Stomped | 4229 | 5B208 | 44E0 | [LoadStunReaction](../Code/Game/AI/BlotlingSettings.cpp#L117) |
| StuckInGeometry | 12E92 | 1B0728 | 13D94 | [LoadIdle](../Code/Game/AI/BehaviorSettings.cpp#L313) |
| Stunned | 12EB6 | 1B0F74 | 1465C | 12E4F4 |
| TeamSwitch | 12EBE | 1B1324 | 13F4C | 1B15B4 |
| Teleport | 12FB2 | 1B2894 | 14274 | [LoadDistanceWait](../Code/Game/AI/BehaviorSettings.cpp#L326) |
| Test | 12FE1 | 1B2F98 | 14870 | 12E4F4 |
| TheBlobAnvil | 5BC1 | 607F0 | 467C | 12E4F4 |
| TheBlobDeath | 5BCE | 60D58 | 4CD8 | 12E4F4 |
| TheBlobMeleeAttack | 5BDB | 61218 | 4B40 | [LoadMelee](../Code/Game/AI/BehaviorSettings.cpp#L192) |
| TheBlobPaintThin | 5BEE | 61480 | 4BCC | 12E4F4 |
| TheBlobPhysicalHitReaction | 5BFF | 618C4 | 46E0 | [LoadStimReaction](../Code/Game/AI/EnemySettings.cpp#L295) |
| TheBlobThinnerBallAttack | 5C1A | 61C20 | 45B0 | 61F64 |
| TheBlobVacuum | 5CC3 | 63308 | 4C30 | [LoadVacuum](../Code/Game/AI/EnemySettings.cpp#L344) |
| TheBlobWatchAttraction | 5DE7 | 65A30 | 4548 | [LoadExitAttraction](../Code/Game/AI/BlotlingSettings.cpp#L130) |
| ThinnerDamageReaction | 5811 | 59DBC | 4964 | [LoadStimReaction](../Code/Game/AI/EnemySettings.cpp#L295) |
| TronPete | 7664 | 10A784 | 386C | [LoadAttack](../Code/Game/AI/BehaviorSettings.cpp#L7) |
| Vend | 13279 | 1B8F0C | 13BA0 | [LoadSell](../Code/Game/AI/BehaviorSettings.cpp#L430) |
| Wander | 12FE6 | 1B3158 | 14804 | [LoadWander](../Code/Game/AI/BehaviorSettings.cpp#L347) |
| WatchAttraction | 13058 | 1B4674 | 14724 | [LoadAttraction](../Code/Game/AI/BehaviorSettings.cpp#L375) |

## Names from a single virtual getter

These initializers store the literal in the same location read by slot 0x30.

| Name | Literal (.rodata) | Getter (.text) | Dispatch table (.data) | Settings (.text) |
| --- | ---: | ---: | ---: | --- |
| ShadowBlotInhale | D6CD | FBAC0 | 3580 | FC078 |
| ShadowBlotGround | D60C | F9EEC | 3624 | [LoadAttack](../Code/Game/AI/BehaviorSettings.cpp#L7) |
| ShadowBlot | CC0F | EF380 | 36B0 | [LoadAttack](../Code/Game/AI/BehaviorSettings.cpp#L7) |
| ZombieVulnerability | ED9D | 110398 | 3484 | 12E4F4 |
| AnimatronicHook | ECF1 | 10DA54 | 34E8 | [LoadAttack](../Code/Game/AI/BehaviorSettings.cpp#L7) |
| KamikazeCountdown | AE9E | CDADC | 3E68 | [LoadWindupPlayback](../Code/Game/AI/BlotlingSettings.cpp#L245) |
| KamikazePassiveReaction | AF89 | CF2C8 | 3ECC | [LoadReactionInterval](../Code/Game/AI/BlotlingSettings.cpp#L264) |
| KamikazeScare | AFB6 | CF940 | 3F48 | [LoadScarePlayback](../Code/Game/AI/BlotlingSettings.cpp#L277) |
| KamikazeChase | ADC8 | CBF00 | 3FAC | [LoadBombChase](../Code/Game/AI/BlotlingSettings.cpp#L203) |
| Docile | AD02 | C9B08 | 4010 | 12E4F4 |
| BlotlingPuddle | AD09 | CA080 | 4074 | [LoadPuddle](../Code/Game/AI/BlotlingSettings.cpp#L170) |
| FodderBlotlingSpotEnemy | AD50 | CB184 | 40D8 | [LoadAlarmMode](../Code/Game/AI/BlotlingSettings.cpp#L184) |
| FodderBlotlingWander | AD8A | CB934 | 413C | [LoadWander](../Code/Game/AI/BehaviorSettings.cpp#L347) |

## Brain behavior lookups

The [lookup loop](../Code/Game/AI/BehaviorLookup.cpp) compares a factory address with the result of the virtual method at table offset 0x08. The method at 0x30 and the adjacent name initializer identify the behavior through shared storage.

| Behavior | Lookup (.text) | Factory (.text) | Table (.data) | Name (.rodata) |
| --- | ---: | ---: | ---: | ---: |
| BeetleworxCannonBerserk | 42B4C | 3EC50 | 5324 | 4AE5 |
| BeetleworxCrawlerSpin | 4CC0C | 48574 | 51DC | 50CD |
| BeetleworxCrawlerVulnerable | 4A1FC | 4C018 | 5138 | 5314 |
| BlotTentacleReachOut | 671AC | 666C4 | 4418 | 5E47 |
| ChaseTarget | 19D4BC | 1A2290 | 14A78 | 128A2 |
| RobotArmGeneral | 5D9C0 | 5C9B8 | 3BA4 | 5983 |
| ShadowBlot | FB298 | EF468 | 36B0 | CC0F |
| ShadowBlotGround | F8EE8 | F9FD4 | 3624 | D60C |
| ShadowBlotInhale | F043C | FBBA8 | 3580 | D6CD |
| Stomped | 4FF20 | 5B330 | 44E0 | 4229 |
| TheBlobVacuum | 60BA8 | 63430 | 4C30 | 5CC3 |

## Crawler spin and damage reactions

Entries below are .text offsets reached through each table. Some classes inherit common methods.

- **AnvilDamageReaction** `+24 → 573D8`, `+68 → 59180`, `+6C → 5A5C0`, `+70 → 5A5B0`, `+74 → 5A5B8`
- **BeetleworxCrawlerSpin** `+1C → 4A490`, `+20 → 19ED78`, `+24 → 4A494`, `+4C → 4A8D8`, `+50 → 4A984`, `+5C → 4A558`, `+70 → 4A4E8`
- **KnockbackDamageReaction** `+24 → 573D8`, `+68 → 5A284`, `+6C → 58B9C`, `+70 → 5A28C`, `+74 → 5A294`
- **PaintDamageReaction** `+24 → 573D8`, `+68 → 59DA4`, `+6C → 58B9C`, `+70 → 59DAC`, `+74 → 59DB4`
- **PhysicalDamageReaction** `+24 → 573D8`, `+68 → 5A0E4`, `+6C → 58B9C`, `+70 → 5A0EC`, `+74 → 5A0F4`
- **SpinDamageReaction** `+24 → 573D8`, `+68 → 5A42C`, `+6C → 58B9C`, `+70 → 5A434`, `+74 → 5A43C`
- **ThinnerDamageReaction** `+24 → 573D8`, `+68 → 59F44`, `+6C → 58B9C`, `+70 → 59F4C`, `+74 → 59F54`
