@echo off
set UE=C:\Users\Administrator\Epic Games\UE_5.3
set PROJ=C:\work\fight3\14733\reference_project\FightArena.uproject
set LOG=C:\work\fight3\14733\verification\run_auto.log
start "" "%UE%\Engine\Binaries\Win64\UnrealEditor.exe" "%PROJ%" -game -windowed -ResX=1280 -ResY=720 -abslog="%LOG%" -fightauto