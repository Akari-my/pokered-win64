@echo off
rem Wrapper C: usa Zig come compilatore C per CMake.
rem Cerca zig.exe nell'ambiente, poi nel pacchetto pip "ziglang".
setlocal enabledelayedexpansion

if defined ZIG_EXE if exist "%ZIG_EXE%" (
    "%ZIG_EXE%" cc %*
    exit /b %ERRORLEVEL%
)

where zig >nul 2>&1
if %ERRORLEVEL%==0 (
    zig cc %*
    exit /b %ERRORLEVEL%
)

for /f "delims=" %%i in ('python -c "import ziglang,os;print(os.path.join(os.path.dirname(ziglang.__file__),'zig.exe'))" 2^>nul') do set "ZIG_EXE=%%i"
if defined ZIG_EXE if exist "!ZIG_EXE!" (
    "!ZIG_EXE!" cc %*
    exit /b %ERRORLEVEL%
)

echo [zigcc] zig non trovato. Installa con: pip install ziglang 1>&2
exit /b 1
