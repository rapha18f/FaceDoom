@echo off
echo ========================================
echo Copiando DLLs necessarias para o FaceDoom
echo ========================================

set MSYS64=H:\PortableApps\msys64\mingw64\bin
set TARGET=H:\Projetos\Github\FaceDoom\build-facial

echo.
echo Copiando DLLs do MSYS2 para a pasta do executavel...
echo.

copy "%MSYS64%\libstdc++-6.dll" "%TARGET%"
copy "%MSYS64%\libgcc_s_seh-1.dll" "%TARGET%"
copy "%MSYS64%\libwinpthread-1.dll" "%TARGET%"
copy "%MSYS64%\libopencv_core-413.dll" "%TARGET%"
copy "%MSYS64%\libopencv_highgui-413.dll" "%TARGET%"
copy "%MSYS64%\libopencv_imgproc-413.dll" "%TARGET%"
copy "%MSYS64%\libopencv_imgcodecs-413.dll" "%TARGET%"
copy "%MSYS64%\libopencv_videoio-413.dll" "%TARGET%"

echo.
echo DLLs copiadas com sucesso!
echo.
echo Agora execute:
echo cd H:\Projetos\Github\FaceDoom\build-facial
echo .\FaceDoom.exe
echo.
pause