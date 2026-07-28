@echo off
echo ========================================
echo Compilando Chocolate Doom...
echo ========================================
cd build
cmake ..\chocolate-doom\ -G "Ninja"
ninja chocolate-doom
cd ..

echo ========================================
echo Compilando FaceDoom...
echo ========================================
if not exist build-facial mkdir build-facial
cd build-facial
cmake .. -G "Ninja" -DOpenCV_DIR="D:\PortableApps\msys64\mingw64\lib\cmake\opencv4"
ninja
cd ..

echo ========================================
echo Compilacao concluida!
echo ========================================
echo Jogo: build\src\chocolate-doom.exe
echo Controle Facial: build-facial\FaceDoom.exe
pause