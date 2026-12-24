# Third-party notices

ViceCheats is an unofficial single-player mod. It is not affiliated with,
endorsed by or sponsored by Rockstar Games, Take-Two Interactive, VODKA or the
ViceHook project.

## ViceHook SDK and data tables

- `include/types.h`, `include/nativecaller.h` — based on the ViceHook plugin SDK
  (<https://github.com/0x000NULL/vicehook>), MIT License,
  Copyright (c) 2026 Ethan Aldrich.
- `include/spawnlist.h`, `include/weaponlist.h`, `include/weatherlist.h` —
  vehicle, weapon and weather tables derived from ViceHook's ViceMenu data
  (same project, MIT License, Copyright (c) 2026 Ethan Aldrich) for game build
  1.0.2.1.

The MIT license text above is available at
<https://github.com/0x000NULL/vicehook/blob/main/LICENSE>.

## GTA VI NativeDB

- `include/natives.h` is generated from the GTA VI NativeDB of ScriptHook VI
  (<https://github.com/modpapi/scripthook-vi>), licensed under
  [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

  Changes: the database was turned into C++ wrapper functions for ViceHook;
  native IDs are the script handlers' own 64-bit IDs; functions are grouped by
  namespace. Some entries are unnamed (`_0x...`) where the original database has
  no confirmed name.

## Build tools

- [Zig](https://ziglang.org/) (compiler, MIT License) — not included in this
  repository.
- [Python](https://www.python.org/) (build scripts, PSF License) — not included
  in this repository.
