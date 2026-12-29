<div align="center">

# Disney Epic Mickey

**A matching decompilation of the original Wii release**

[![Overall source recovery](docs/progress.svg)](sections.md)
[![Game REL source recovery](docs/progress-rel.svg)](sections.md#filesmickeyf213923213924rel)
[![Main DOL source recovery](docs/progress-dol.svg)](sections.md#sysmaindol)

![Platform](https://img.shields.io/badge/Wii-SEME4Q%20%C2%B7%20USA%20rev%200-1287b8?style=flat-square)
![Language](https://img.shields.io/badge/PowerPC-C%20%2F%20C%2B%2B-343b49?style=flat-square)

[Progress](sections.md) · [Source](Code) · [Documentation](docs/Gameplay.md) · [Building](#building) · [Contributing](CONTRIBUTING.md)

</div>

The goal is to recover readable C and C++ for Disney Epic Mickey, from the game and MouseTrap engine down to the Wii runtime. A complete build must reproduce every byte of the original executables from source alone.

## Progress

<!-- progress:start -->

| Target | Source bytes | File bytes | Recovered |
| --- | ---: | ---: | ---: |
| `main.dol` | 881,809 | 7,318,496 | 12.0490% |
| `MickeyF213923.213924.rel` | 2,145,756 | 6,805,624 | 31.5292% |
| **Total** | **3,027,565** | **14,124,120** | **21.4354%** |

<!-- progress:end -->

Both outputs currently match their retail SHA-256 hashes. The linker still uses original objects for unrecovered regions. Only ranges built from recovered source count toward progress.

See the [section breakdown](sections.md) for individual files and the [target manifest](targets.json) for sizes and hashes.

## Repository

| Directory | Contents |
| --- | --- |
| [Code/Game](Code/Game) | Game systems and scene logic |
| [Code/Engine](Code/Engine) | Components, entities and serialization |
| [src](src) | Runtime, platform code and functions awaiting identification |
| [config](config) | Symbols, object boundaries, compiler bindings and link layout |
| [docs](docs) | [Gameplay guide](docs/Gameplay.md), [Lua script reference](docs/ScriptAPI.md), [engine index](docs/Engine.md), [component index](docs/component-index.md) and [build research](docs/Research.md) |
| [drafts](drafts) | Work in progress, excluded from the build and progress totals |

## Setup

The tested environment is Windows x64 with Python 3.14. Supply your own dump of the USA Wii release, revision 0. Game files and compiler binaries are excluded from this repository.

1. Download [decomp-toolkit v1.9.1 for Windows x64](https://github.com/encounter/decomp-toolkit/releases/download/v1.9.1/dtk-windows-x86_64.exe) and save it as `local/dtk.exe`.
2. Place the CodeWarrior Wii 1.3 tools in `local/Wii/1.3/`. The directory should contain `mwcceppc.exe`, `mwldeppc.exe` and their support files. See [toolchain details](docs/Research.md#mixed-source-build).
3. From the repository root, extract the disc once. Replace the example path with your own.

```powershell
python retail.py extract "C:\Games\SEME4Q.rvz"
```

## Building

```powershell
python rebuild.py --fresh
```

This splits the original DOL and REL, compiles the recovered units, links both targets and verifies their hashes. Outputs go to `build/SEME4Q/`. For source-only edits, run `python rebuild.py`. Repeat the fresh build after changing symbols or object boundaries.

## Verification

| Command | Purpose |
| --- | --- |
| `python retail.py verify` | Check the size and SHA-256 of both staged binaries |
| `python -m tools.linked_layout` | Verify DOL copy and clear tables, linked ELF contents and REL BSS layout |
| `python -m tools.rel_batch --all` | Compare code and relocations for every explicit REL object |
| `python -m tools.compare` | Locate differences in the latest linked outputs |
| `python audit.py` | Refresh progress after a successful build and test rejection of altered copies |
| `python tests/run.py` | Run the host behavior tests with g++ on PATH |

## Acknowledgments

Built with [decomp-toolkit](https://github.com/encounter/decomp-toolkit). The repository presentation takes inspiration from [Petari](https://github.com/SMGCommunity/Petari).

This is an independent research project unaffiliated with Disney or Nintendo.
