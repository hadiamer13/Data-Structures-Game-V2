# Vault Heist: The Escape Network (Deliverable 2)

This is the Deliverable 2 C++17/SFML game. It loads ten predefined missions from `DS-Project/levels/`, runs the production algorithms through `GameSession`, and displays live algorithm state, events, validation, heat, mistakes, stars, and results.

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
- Campaign: choose among ten missions across five acts. Normal progression unlocks missions in order; the `DEBUG UNLOCKS` control temporarily opens every mission for testing.
- Briefing: Enter Mission or return to Campaign.
- Level: Run executes the algorithm to completion, Step advances the next algorithm state or player decision, and Restart resets the mission. Select vertices or edges as requested by the mission. Press `D` in Mission 1.2 to switch between BFS and DFS.
- Result: review the validated outcome, stars, heat, mistakes, and available algorithm result; replay the mission or return to Campaign.
- Press `Escape` to leave the active screen using its available back or replay action.

## GUI files

GUI code is under `DS-Project/gui/`; D2 contracts are under `DS-Project/contracts/`; D2 graph storage is under `DS-Project/engine/`; copied visual assets are under `DS-Project/assets/`. The Deliverable 1 repository remains a read-only visual reference.
