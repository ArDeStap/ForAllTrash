try
{
$enc = [System.Text.Encoding]::GetEncoding("windows-1251")

$wshell = New-Object -ComObject wscript.shell;
$wshell.AppActivate('title of the application window')
[int]$n = 0
[int]$IsNotRunning = 0
[string]$WindowName = "Табель учета времени сотрудников 1/2"
$encconsumerkey = $enc.GetBytes($WindowName)
$WindowName = [System.Text.Encoding]::GetEncoding("utf-8").GetString($encconsumerkey)

While (! ((Get-Process 1cv8c | where {$_.mainwindowtitle -match $WindowName}).MainWindowTitle -eq $WindowName))
{
    $n += 1
    Start-Sleep 1
    If (25 -eq $n)
    {
        $IsNotRunning = 1
        break
    }
}

if (0 -eq $IsNotRunning)
{
    $p = Get-Process 1cv8c | where {$_.mainwindowtitle -match $WindowName}

    Write-Output "Pressing TAB key"
    Start-Sleep 2
    #$wshell.AppActivate($p)
    Start-Sleep 0.5
    $wshell.SendKeys("{TAB}")
    Start-Sleep 0.5
    $wshell.SendKeys("{TAB}")
    Start-Sleep 0.5
    $wshell.SendKeys("{ENTER}")
    Start-Sleep 2
    Stop-Process -InputObject $p
} else 
{
    Write-Output "Cant find process"
}
}
catch
{
Write-Output "Error"
}