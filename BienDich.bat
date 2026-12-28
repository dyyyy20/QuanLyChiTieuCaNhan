@echo off
chcp 65001 >nul
setlocal

set "PATH=C:\msys64\ucrt64\bin;%PATH%"
set "THU_MUC_GOC=%~dp0"
cd /d "%THU_MUC_GOC%"

echo [1/3] Cau hinh du an voi CMake + Ninja...
cmake -S . -B Build -G Ninja -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo [LOI] Cau hinh CMake that bai!
    if /i not "%~1"=="--khongdung" pause
    exit /b 1
)

echo [2/3] Bien dich ma nguon...
cmake --build Build
if errorlevel 1 (
    echo [LOI] Bien dich that bai!
    if /i not "%~1"=="--khongdung" pause
    exit /b 1
)

if not exist "Main\DuLieu" mkdir "Main\DuLieu"

echo [3/3] Dong goi thu vien Qt va runtime UCRT64 vao thu muc Main...
windeployqt6 --no-translations --compiler-runtime "Main\QuanLyChiTieu.exe"
if errorlevel 1 (
    echo [CANH BAO] windeployqt6 gap loi khi dong goi DLL.
    if /i not "%~1"=="--khongdung" pause
    exit /b 1
)

if exist "C:\msys64\usr\bin\ldd.exe" (
    powershell -NoProfile -Command "$goc='Main'; $tep=Get-ChildItem -Path $goc -Recurse -Include *.exe,*.dll; $daCo=@{}; foreach($f in $tep){ $kq=& 'C:\msys64\usr\bin\ldd.exe' $f.FullName 2>$null; foreach($d in $kq){ if($d -match '=> /ucrt64/bin/([^ ]+\.dll)'){ $ten=$matches[1]; if(-not $daCo.ContainsKey($ten)){ $daCo[$ten]=$true; $nguon='C:\msys64\ucrt64\bin\'+$ten; $dich=Join-Path $goc $ten; if((Test-Path $nguon) -and (-not (Test-Path $dich))){ Copy-Item $nguon $dich -Force } } } } }"
)

echo.
echo ======================================================
echo  BIEN DICH THANH CONG!
echo  Chay file: %THU_MUC_GOC%Main\QuanLyChiTieu.exe
echo ======================================================
if /i not "%~1"=="--khongdung" pause
exit /b 0
