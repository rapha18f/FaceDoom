@echo off
echo Compilando instalador do FaceDoom...
echo.

cd /d H:\Projetos\Github\FaceDoom
"H:\PortableApps\InnoSetup\iscc.exe" installer.iss

if errorlevel 1 (
    echo.
    echo ERRO: Falha na compilacao!
    pause
    exit /b 1
)

echo.
echo INSTALADOR CRIADO COM SUCESSO!
echo Arquivo: FaceDoom_1.0_Portable.exe
pause