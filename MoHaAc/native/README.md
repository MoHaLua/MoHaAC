# MoHa AntiCheat Enterprise - Native Module

## Features
- **AES-256 Encrypted Tunnel** — All HWID/scan data encrypted via Windows CryptAPI AES-256-CBC with session key rotation every 120s
- **Runtime Lua Code Hashing** — SHA-256 verification of critical Lua resource files detects tampering
- **Memory Signature Scanning** — Pattern-matches known cheat signatures (CheatEngine, Macho hooks, Fodo detours)
- **Comprehensive Anti-Debug** — NtQueryInformationProcess, PEB flags, hardware breakpoints, kernel debugger, parent process validation
- **HWID Deep Collection** — 8-component HWID via WMI + Win32 API, encrypted before returning to Lua
- **Process/Module Blacklist** — Scans for known cheat processes (CheatEngine, Fodo, Moon, Macho, etc.) and injected DLLs

## Compilation Requirements

The DLL requires a complete Visual Studio installation with the Windows 10 SDK component.

### Option 1: Run compile_native.bat
1. Open `compile_native.bat` in the native/ directory
2. Double-click to run — it auto-detects VS 2022 Build Tools
3. Output: `native/build/MoHaAntiCheatEnterprise.dll`

### Option 2: Manual compilation
```
call "C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64
cl.exe /nologo /O2 /MT /W3 /EHsc /GL /guard:cf /std:c++17 ^
    /I"native/vendor" /I"native/vendor/sdk" ^
    /Fo"native/build/main.obj" ^
    /Fe"native/build/MoHaAntiCheatEnterprise.dll" ^
    native/main.cpp ^
    /link /DLL /GUARD:CF /LTCG ^
    iphlpapi.lib psapi.lib wbemuuid.lib advapi32.lib ^
    ws2_32.lib crypt32.lib dbghelp.lib winmm.lib bcrypt.lib
```

### Required SDK Components
- Visual Studio 2022 Build Tools (or Community/Professional)
- Windows 10 SDK (10.0.20348.0 or later) — **must be installed as a VS component**
- Desktop development with C++ workload

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                     FiveM GTA5 Process                       │
│  ┌─────────────────────┐    ┌──────────────────────────────┐ │
│  │  Lua Resource        │    │  MoHaAntiCheatEnterprise.dll │ │
│  │  (anticheat_*.lua)   │◄──►│                              │ │
│  │                     │    │  • AES-256 key exchange       │ │
│  │  moha:detectclient  │    │  • HWID encrypted to Lua     │ │
│  │  CallNative(..)     │    │  • Memory/process scanning   │ │
│  └─────────────────────┘    │  • Anti-debug + PE integrity │ │
│                             │  • Code hashing verification  │ │
│                             └──────────────────────────────┘ │
└─────────────────────────────────────────────────────────────┘
         │
         ▼
┌────────────────────────────────┐
│  FXServer                      │
│  • DirectBan                   │
│  • Watchdog v6.1               │
│  • Encrypted HWID processing   │
│  • Session key management      │
└────────────────────────────────┘
```

## Session Key Flow
1. DLL generates 256-bit AES session key + 256-bit HMAC key on load
2. Key published to Lua via `MOHA_GET_SESSION_KEY` native
3. Lua stores key per-player and forwards to server
4. All native responses encrypted with AES-256-CBC (prefix "ENC:")
5. Key rotates every 120 seconds — old sessions invalidated

## Deploying the DLL
1. Copy `MoHaAntiCheatEnterprise.dll` to your resource's `native/` folder
2. The fxmanifest.lua already declares all MOHA_* natives
3. Resource auto-detects native availability on start
4. Falls back to Lua-only mode if DLL not loaded

## Troubleshooting
- **"Native module NOT loaded"**: DLL not found or wrong FiveM version; check server logs
- **Compile error "cannot open include file"**: Windows 10 SDK missing — install via VS Installer modify
- **"Lua-only fallback mode"**: All features work without DLL; AES tunnel and code hashing require it
