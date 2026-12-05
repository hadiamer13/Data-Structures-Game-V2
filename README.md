# Vault Heist: The Escape Network (Deliverable 2)

This checkout contains the Deliverable 2 GUI. The GUI currently runs in **DEMO MODE**: it uses the D2 `Graph`, `AlgoState`, `AlgoEvent`, and `PlayerAction` contracts with an isolated set of canned graph/state/event data. The repository does not yet expose a `GameSession` action API or algorithm-produced state/results, so demo playback is not algorithm execution or correctness evidence.

## Local build used in this workspace

The current checkout includes SFML 2.6.2 headers and MSVC import libraries/runtime DLLs. From the repository root, build the solution with:

```powershell
& 'C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe' 'DS-Project-V2.sln' /p:Configuration=Release /p:Platform=x64 /p:TrackFileAccess=false /m:1
```

Run from either the repository root or `DS-Project`; the asset loader checks both locations and the executable output folder:

From the repository root, launch with `./DS-Project/bin/x64/Release/vaultescape.exe` (PowerShell accepts the forward slashes). The command below shows the `DS-Project` working-directory form.

```powershell
Set-Location DS-Project
.\bin\x64\Release\vaultescape.exe
```

The project context specifies SFML 2.6.1 and MinGW for the prescribed shared toolchain. This workstation's available SFML package is 2.6.2 and its libraries are MSVC `.lib` files, so the local MSBuild configuration is a workstation verification path, not a substitute for resolving the required 2.6.1/MinGW package before cross-machine delivery.

## Controls

- Main menu: Start Campaign, Instructions, Exit.
- Campaign: choose one of the ten missions across five acts.
- Briefing: Enter Mission or return to Campaign.
- Level: Run plays the canned event sequence, Step advances one event, Restart resets the demo, and clicking a vertex/edge records a demo selection.
- Escape returns to the preceding screen.
- Demo Result appears after the canned event sequence reaches its end. Its sample outcome and stars are illustrative and are not validated game results.

## GUI files

GUI code is under `DS-Project/gui/`; D2 contracts are under `DS-Project/contracts/`; D2 graph storage is under `DS-Project/engine/`; copied visual assets are under `DS-Project/assets/`. The Deliverable 1 repository remains a read-only visual reference.
