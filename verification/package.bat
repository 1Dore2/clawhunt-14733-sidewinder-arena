@echo off
set UE=C:\Users\Administrator\Epic Games\UE_5.3
set PROJ=C:\work\fight3\14733\reference_project\FightArena.uproject
set OUT=C:\work\fight3\14733\packaged
set LOG=C:\work\fight3\14733\verification\uat_package.log
if exist C:\work\pack.done del /f /q C:\work\pack.done
call "%UE%\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="%PROJ%" -noP4 -platform=Win64 -clientconfig=Shipping -build -cook -stage -archive -archivedirectory="%OUT%" -pak -nodebuginfo -utf8output > "%LOG%" 2>&1
echo EXIT=%ERRORLEVEL% > C:\work\fight3\14733\verification\uat_package.exit
echo DONE > C:\work\pack.done