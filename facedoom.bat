@echo off
setlocal enabledelayedexpansion

set PROJECT=D:\Projetos\Github\FaceDoom
set BUILD_DOOM=%PROJECT%\build-doom
set BUILD_FACIAL=%PROJECT%\build-facial
set DIST=%PROJECT%\dist
set MSYS64=D:\PortableApps\msys64\mingw64
set OPENCV_DIR=%MSYS64%\lib\cmake\opencv4

cd /d %PROJECT%

:menu
cls
echo ========================================
echo      FACEDOOM - SCRIPT UNIFICADO
echo ========================================
echo.
echo [1] Compilar Tudo (Doom + FaceDoom)
echo [2] Compilar Apenas FaceDoom
echo [3] Compilar Apenas Chocolate Doom
echo [4] Testar FaceDoom
echo [5] Empacotar para Distribuicao
echo [6] Limpar Builds
echo [7] SAIR
echo.
set /p opcao="Escolha uma opcao: "

if "%opcao%"=="1" goto compilar_tudo
if "%opcao%"=="2" goto compilar_facial
if "%opcao%"=="3" goto compilar_doom
if "%opcao%"=="4" goto testar
if "%opcao%"=="5" goto empacotar
if "%opcao%"=="6" goto limpar
if "%opcao%"=="7" goto sair
goto menu

:compilar_doom
echo.
echo ========================================
echo COMPILANDO CHOCOLATE DOOM (SEM OPENCV)
echo ========================================

if not exist "%BUILD_DOOM%" mkdir "%BUILD_DOOM%"
cd "%BUILD_DOOM%"

echo.
echo [1/3] Gerando arquivos CMake...
cmake ..\chocolate-doom -G "Ninja" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo ❌ ERRO: Falha no CMake do Chocolate Doom!
    cd %PROJECT%
    pause
    exit /b 1
)

echo.
echo [2/3] Compilando...
ninja chocolate-doom
if errorlevel 1 (
    echo ❌ ERRO: Falha na compilacao do Chocolate Doom!
    cd %PROJECT%
    pause
    exit /b 1
)

echo.
echo [3/3] Verificando executavel...
if exist "%BUILD_DOOM%\src\chocolate-doom.exe" (
    echo ✅ Chocolate Doom compilado com sucesso!
    echo    Local: %BUILD_DOOM%\src\chocolate-doom.exe
) else (
    echo ❌ ERRO: Executavel nao encontrado!
    cd %PROJECT%
    pause
    exit /b 1
)

cd %PROJECT%
exit /b 0

:compilar_facial
echo.
echo ========================================
echo COMPILANDO FACEDOOM (COM OPENCV)
echo ========================================

if not exist "%BUILD_FACIAL%" mkdir "%BUILD_FACIAL%"
cd "%BUILD_FACIAL%"

echo.
echo [1/4] Verificando OpenCV...
if not exist "%OPENCV_DIR%\OpenCVConfig.cmake" (
    echo ❌ ERRO: OpenCV nao encontrado!
    cd %PROJECT%
    pause
    exit /b 1
)
echo ✅ OpenCV encontrado!

echo.
echo [2/4] Gerando arquivos CMake...
cmake .. -G "Ninja" -DOpenCV_DIR="%OPENCV_DIR%" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo ❌ ERRO: Falha no CMake do FaceDoom!
    cd %PROJECT%
    pause
    exit /b 1
)

echo.
echo [3/4] Compilando...
ninja
if errorlevel 1 (
    echo ❌ ERRO: Falha na compilacao do FaceDoom!
    cd %PROJECT%
    pause
    exit /b 1
)

echo.
echo [4/4] Verificando executavel...
if exist "%BUILD_FACIAL%\FaceDoom.exe" (
    echo ✅ FaceDoom compilado com sucesso!
    echo    Local: %BUILD_FACIAL%\FaceDoom.exe
) else (
    echo ❌ ERRO: Executavel nao encontrado!
    cd %PROJECT%
    pause
    exit /b 1
)

cd %PROJECT%
exit /b 0

:compilar_tudo
echo.
echo ========================================
echo COMPILANDO TUDO
echo ========================================
call :compilar_doom
if errorlevel 1 goto erro
call :compilar_facial
if errorlevel 1 goto erro
echo.
echo ✅ Compilacao completa!
pause
goto menu

:testar
echo.
echo ========================================
echo TESTANDO FACEDOOM
echo ========================================
if not exist "%BUILD_FACIAL%\FaceDoom.exe" (
    echo ❌ FaceDoom nao compilado!
    pause
    goto menu
)
cd "%BUILD_FACIAL%"
start "" FaceDoom.exe
echo ✅ FaceDoom iniciado!
pause
goto menu

:empacotar
echo.
echo ========================================
echo EMPACOTANDO PARA DISTRIBUICAO
echo ========================================
if not exist "%BUILD_FACIAL%\FaceDoom.exe" (
    echo ❌ FaceDoom nao compilado!
    pause
    goto menu
)

rmdir /s /q "%DIST%" 2>nul
mkdir "%DIST%"
mkdir "%DIST%\haarcascades"

:: Copiar executáveis
copy "%BUILD_FACIAL%\FaceDoom.exe" "%DIST%\"
if exist "%BUILD_DOOM%\src\chocolate-doom.exe" (
    copy "%BUILD_DOOM%\src\chocolate-doom.exe" "%DIST%\"
)

:: Copiar DLLs do FaceDoom
for %%d in (libstdc++-6.dll libgcc_s_seh-1.dll libwinpthread-1.dll libopencv_core-413.dll libopencv_highgui-413.dll libopencv_imgproc-413.dll libopencv_imgcodecs-413.dll libopencv_videoio-413.dll) do (
    if exist "%BUILD_FACIAL%\%%d" copy "%BUILD_FACIAL%\%%d" "%DIST%\"
    if exist "%MSYS64%\bin\%%d" copy "%MSYS64%\bin\%%d" "%DIST%\"
)

:: Copiar arquivos de detecção
if exist "%MSYS64%\share\opencv4\haarcascades\*.xml" (
    copy "%MSYS64%\share\opencv4\haarcascades\*.xml" "%DIST%\haarcascades\"
)

:: Copiar WAD (se existir)
if exist "%PROJECT%\DOOM.WAD" copy "%PROJECT%\DOOM.WAD" "%DIST%\"

:: Criar script de execução
(
echo @echo off
echo echo Iniciando FaceDoom + Doom...
echo start FaceDoom.exe
echo timeout /t 2 /nobreak ^>nul
echo chocolate-doom.exe -iwad DOOM.WAD
) > "%DIST%\Iniciar_FaceDoom.bat"

echo ✅ Distribuição criada em: %DIST%
pause
goto menu

:limpar
echo.
echo ========================================
echo LIMPANDO BUILDS
echo ========================================
rmdir /s /q "%BUILD_DOOM%" 2>nul
rmdir /s /q "%BUILD_FACIAL%" 2>nul
rmdir /s /q "%DIST%" 2>nul
echo ✅ Builds removidos!
pause
goto menu

:erro
echo ❌ OCORREU UM ERRO!
pause
goto menu

:sair
exit /b 0