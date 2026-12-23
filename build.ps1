$ErrorActionPreference = "Stop"

zig c++ -target x86_64-windows-gnu -Os -std=c++17 -municode `
  '-Wl,--subsystem,windows' -s src/main.cpp -o ToolboxUltimate.exe `
    -luser32 -lgdi32 -lgdiplus -lshell32 -lcomctl32 -lcomdlg32 -ladvapi32 `
      -lole32 -loleaut32 -luuid -lwinmm -lwininet -lws2_32 -lbcrypt `
        -liphlpapi -lpdh -lpowrprof -ldwmapi -lshlwapi -lversion

        Write-Host "Build complete: ToolboxUltimate.exe"
        
