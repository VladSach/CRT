@echo off
setlocal

REM Usage: call :Notify "AppId" "Title" "Message"
REM Tries toast notification first, falls back to message box, then console
:Notify

powershell -NoProfile -Command ^
    "try {" ^
    "    [Windows.UI.Notifications.ToastNotificationManager, Windows.UI.Notifications, ContentType = WindowsRuntime] | Out-Null;" ^
    "    $t = [Windows.UI.Notifications.ToastNotificationManager]::GetTemplateContent(1);" ^
    "    $x = $t.GetElementsByTagName('text');" ^
    "    $x.Item(0).InnerText = '%~2';" ^
    "    $x.Item(1).InnerText = '%~3';" ^
    "    [Windows.UI.Notifications.ToastNotificationManager]::CreateToastNotifier('%~1').Show(" ^
    "        [Windows.UI.Notifications.ToastNotification]::new($t));" ^
    "    exit 0" ^
    "} catch { exit 1 }" >nul 2>&1

if not errorlevel 1 exit /b 0

REM message box (works on older Windows)
powershell -NoProfile -Command ^
    "Add-Type -AssemblyName System.Windows.Forms;" ^
    "[System.Windows.Forms.MessageBox]::Show('%~3','%~2'," ^
    "    [System.Windows.Forms.MessageBoxButtons]::OK," ^
    "    [System.Windows.Forms.MessageBoxIcon]::Information) | Out-Null" >nul 2>&1

if not errorlevel 1 exit /b 0

REM console output
echo [NOTIFICATION] %~2: %~3
exit /b 0
endlocal
