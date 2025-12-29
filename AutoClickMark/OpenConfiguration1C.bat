rem @echo off

"C:\Program Files\1cv8\common\1cestart.exe"  ENTERPRISE /S "{ConfigurationAdress}" /DisableStartupMessages /DisableStartupDialogs /DisableSplash  

rem TIMEOUT /T 10 /NOBREAK

powershell -ExecutionPolicy Bypass -File "FindAndClickPrihod.ps1"

pause