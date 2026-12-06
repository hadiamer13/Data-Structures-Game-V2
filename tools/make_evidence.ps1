$ErrorActionPreference = 'Stop'

g++ -std=c++17 -I contracts -I engine -I game tools/trace.cpp engine/*.cpp engine/algorithms/*.cpp game/*.cpp -o trace.exe
if ($LASTEXITCODE -ne 0) { throw 'trace build failed' }

New-Item -ItemType Directory -Force ..\docs\evidence | Out-Null

$runs = @(
    @{ Args = '1.1';     File = '1.1_representation' },
    @{ Args = '1.2';     File = '1.2_bfs_components_cycle' },
    @{ Args = '1.2 dfs'; File = '1.2_dfs' },
    @{ Args = '2.1';     File = '2.1_dijkstra' },
    @{ Args = '2.2';     File = '2.2_bellman_ford' },
    @{ Args = '3.1';     File = '3.1_kruskal' },
    @{ Args = '3.2';     File = '3.2_prim' },
    @{ Args = '4.1';     File = '4.1_kahn' },
    @{ Args = '4.2';     File = '4.2_bipartite' },
    @{ Args = '5.1';     File = '5.1_cut_vertices' },
    @{ Args = '5.2';     File = '5.2_edmonds_karp' }
)

foreach ($run in $runs) {
    $out = "..\docs\evidence\$($run.File).txt"
    $command = ".\trace.exe " + $run.Args + " > `"" + $out + "`""
    cmd /c $command
    if ($LASTEXITCODE -ne 0) { throw "trace failed for $($run.Args)" }
    Write-Host "wrote $out"
}