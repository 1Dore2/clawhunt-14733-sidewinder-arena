param(
  [string]$ProcName = 'UnrealEditor',
  [string]$OutDir = 'C:\work\fight3\14733\verification\screenshots',
  [string]$NoteFile = 'C:\work\fight3\14733\verification\brutus-run.log'
)
Add-Type -AssemblyName System.Drawing
Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class FB {
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr hdc, uint flags);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, UIntPtr extra);
  [DllImport("user32.dll")] public static extern uint MapVirtualKey(uint code, uint type);
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
}
"@
function Note([string]$s) { Add-Content -Path $NoteFile -Value ((Get-Date -Format 'HH:mm:ss.fff') + ' ' + $s) -Encoding UTF8 }
$script:Proc=$null
function Press([int]$vk,[int]$ms=80){ $sc=[FB]::MapVirtualKey([uint32]$vk,0); [FB]::keybd_event([byte]$vk,[byte]$sc,0,[UIntPtr]::Zero); Start-Sleep -Milliseconds $ms; [FB]::keybd_event([byte]$vk,[byte]$sc,2,[UIntPtr]::Zero); Note ("press vk=0x{0:X2}" -f $vk) }
function Hold([int]$vk,[int]$ms){ $sc=[FB]::MapVirtualKey([uint32]$vk,0); [FB]::keybd_event([byte]$vk,[byte]$sc,0,[UIntPtr]::Zero); Start-Sleep -Milliseconds $ms; [FB]::keybd_event([byte]$vk,[byte]$sc,2,[UIntPtr]::Zero); Note ("hold vk=0x{0:X2} ms={1}" -f $vk,$ms) }
function Shot([string]$name){ $h=$script:Proc.MainWindowHandle; $r=New-Object FB+RECT; [void][FB]::GetWindowRect($h,[ref]$r); $w=$r.R-$r.L; $hh=$r.B-$r.T; $bmp=New-Object System.Drawing.Bitmap $w,$hh; $g=[System.Drawing.Graphics]::FromImage($bmp); $hdc=$g.GetHdc(); $ok=[FB]::PrintWindow($h,$hdc,2); $g.ReleaseHdc($hdc); $g.Dispose(); $bmp.Save((Join-Path $OutDir ($name+'.png')),[System.Drawing.Imaging.ImageFormat]::Png); $bmp.Dispose(); Note ("shot {0} ok={1}" -f $name,$ok) }
$deadline=(Get-Date).AddSeconds(120)
while((Get-Date) -lt $deadline){ $script:Proc = Get-Process -Name $ProcName -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1; if($script:Proc){break}; Start-Sleep -Milliseconds 800 }
if(-not $script:Proc){ Note 'NO_WINDOW'; exit 2 }
[void][FB]::SetForegroundWindow($script:Proc.MainWindowHandle)
Start-Sleep -Seconds 5
Press 0x0D 120; Start-Sleep -Milliseconds 900
Press 0x44 100; Start-Sleep -Milliseconds 250
Press 0x44 100; Start-Sleep -Milliseconds 400
Shot 'brutus-select'
Press 0x0D 120; Start-Sleep -Milliseconds 2900
Shot 'brutus-fight'
Hold 0x44 900
Press 0x4C 80; Start-Sleep -Milliseconds 500
Shot 'brutus-special'
Press 0x4B 90; Start-Sleep -Milliseconds 300
Shot 'brutus-heavy'
Note 'brutus sequence complete'