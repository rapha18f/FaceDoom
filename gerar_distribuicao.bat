@echo off
echo ========================================
echo GERANDO DISTRIBUICAO COMPLETA
echo ========================================

set DIST_DIR=H:\Projetos\Github\FaceDoom\dist

echo.
echo 1. Criando pasta de distribuicao...
rmdir /s /q "%DIST_DIR%" 2>nul
mkdir "%DIST_DIR%"

echo.
echo 2. Copiando executavel e DLLs...
xcopy /E /I /Y "H:\Projetos\Github\FaceDoom\build-facial\FaceDoom.exe" "%DIST_DIR%\"
xcopy /E /I /Y "H:\PortableApps\msys64\mingw64\bin\lib*.dll" "%DIST_DIR%\"

echo.
echo 3. Copiando arquivos de deteccao...
mkdir "%DIST_DIR%\haarcascades"
xcopy /E /I /Y "H:\PortableApps\msys64\mingw64\share\opencv4\haarcascades\*.xml" "%DIST_DIR%\haarcascades\"

echo.
echo 4. Criando README...
copy "H:\Projetos\Github\FaceDoom\README.txt" "%DIST_DIR%\"

echo.
echo 5. Criando script de execucao...
(
echo @echo off
echo echo ========================================
echo echo FaceDoom - Controle Facial
echo echo ========================================
echo echo.
echo echo Para usar, mantenha o rosto visivel
echo echo para a webcam.
echo echo.
echo echo Pressione qualquer tecla para iniciar...
echo pause >nul
echo start FaceDoom.exe
) > "%DIST_DIR%\Iniciar_FaceDoom.bat"

echo.
echo 6. Criando arquivo ZIP...
if exist "H:\Program Files\7-Zip\7z.exe" (
    "H:\Program Files\7-Zip\7z.exe" a -tzip "H:\Projetos\Github\FaceDoom\FaceDoom_Portable.zip" "%DIST_DIR%\*"
    echo Compactado com 7-Zip
) else (
    echo 7-Zip nao encontrado. Pacote criado na pasta 'dist'.
)

echo.
echo ========================================
echo DISTRIBUICAO PRONTA!
echo ========================================
echo.
echo Arquivos criados:
echo 1. Pasta: %DIST_DIR%
echo 2. Arquivo ZIP: FaceDoom_Portable.zip (se 7-Zip instalado)
echo.
echo Para distribuir, use o instalador ou a pasta compactada.
pause