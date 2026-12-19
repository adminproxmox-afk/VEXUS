# VCORE
VCORE is a C11 virtual CPU and a local browser-based development environment. It includes a 16-register processor, an assembler for MOV/ADD/SUB/NOP/HALT, and a UI for editing, assembling, stepping through, running and resetting programs.

## Build on Windows (Visual Studio 2022)
```powershell
$cmake = 'C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
& $cmake -S E:\app\VEXUS -B E:\app\VEXUS\build -G 'Visual Studio 17 2022' -A x64
& $cmake --build E:\app\VEXUS\build --config Release
```

## Start the application
```powershell
Set-Location E:\app\VEXUS
.\build\Release\vcore_app.exe
```
Then open http://127.0.0.1:8765. Leave the console window open while using the app. Edit the VASM text, click “Собрать программу”, then step or run. Stop the server with Ctrl+C.

Supported syntax: `MOV R1, 10`, `MOV R1, R2`, `ADD R1, R2`, `SUB R1, R2`, `NOP`, `HALT`. Comments begin with `;` or `#`.
