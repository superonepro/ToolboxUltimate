$ErrorActionPreference = "Stop"

zig c++ -target x86_64-windows-gnu -Os -std=c++17 -municode `
  -Wl,--subsystem,windows -s src/main.cpp -o ToolboxUltimate.exe `
  -lcomctl32 -lcomdlg32 -lbcrypt -lole32 -lgdi32 -lgdiplus `
  -luser32 -lkernel32 -lshell32 -liphlpapi -lpsapi -lws2_32 `
  -lpowrprof -ladvapi32

Write-Host "Built ToolboxUltimate.exe"
