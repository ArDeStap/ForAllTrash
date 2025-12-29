rem @echo off

"C:\Program Files\1cv8\common\1cestart.exe"  ENTERPRISE /S "{ConfigurationAdress}" /DisableStartupMessages /DisableStartupDialogs /DisableSplash

powershell -ExecutionPolicy Bypass -File "test.ps1"

pause