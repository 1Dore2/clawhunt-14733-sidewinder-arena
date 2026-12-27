param(
  [string]$ProcName = 'UnrealEditor',
  [string]$OutDir = 'C:\work\fight3\14733\verification\screenshots',
  [string]$NoteFile = 'C:\work\fight3\14733\verification\combo-run.log'
)
Add-Type -AssemblyName System.Drawing
Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class FC {
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr hdc, uint flags);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, UIntPtr extra);
  [DllImport("user32.dll")] public static extern uint MapVirtualKey(uint code, uint type);
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
}
"@
function Note([string]$s) { Add-Content -Path $NoteFile -Value ((Get-Date -Format 'HH:mm:ss.fff') + ' ' + $s) -Encoding UTF8 }
$script:Proc = $null
function KeyDown([int]$vk) { $sc=[FC]::MapVirtualKey([uint32]$vk,0); [FC]::keybd_event([byte]$vk,[byte]$sc,0,[UIntPtr]::Zero) }
function KeyUp([int]$vk) { $sc=[FC]::MapVirtualKey([uint32]$vk,0); [FC]::keybd_event([byte]$vk,[byte]$sc,2,[UIntPtr]::Zero) }
function Press([int]$vk,[int]$ms=70){ KeyDown $vk; Start-Sleep -Milliseconds $ms; KeyUp $vk }
function Hold([int]$vk,[int]$ms){ KeyDown $vk; Start-Sleep -Milliseconds $ms; KeyUp $vk }
function Shot([string]$name) {
  $h=$script:Proc.MainWindowHandle; $r=New-Object FC+RECT; [void][FC]::GetWindowRect($h,[ref]$r)
  $w=$r.R-$r.L; $hh=$r.B-$r.T
  $bmp=New-Object System.Drawing.Bitmap $w,$hh; $g=[System.Drawing.Graphics]::FromImage($bmp); $hdc=$g.GetHdc()
  $ok=[FC]::PrintWindow($h,$hdc,2); $g.ReleaseHdc($hdc); $g.Dispose()
  $bmp.Save((Join-Path $OutDir ($name + '.png')),[System.Drawing.Imaging.ImageFormat]::Png); $bmp.Dispose()
  Note ("shot {0} ok={1}" -f $name, $ok)
}
$deadline=(Get-Date).AddSeconds(120)
while((Get-Date) -lt $deadline){
  $script:Proc = Get-Process -Name $ProcName -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
  if($script:Proc){break}; Start-Sleep -Milliseconds 800
}
if(-not $script:Proc){ Note 'NO_WINDOW'; exit 2 }
[void][FC]::SetForegroundWindow($script:Proc.MainWindowHandle)
Start-Sleep -Seconds 5
Press 0x0D 120; Start-Sleep -Milliseconds 900
Press 0x0D 120; Start-Sleep -Milliseconds 2900
for($i=1; $i -le 6; $i++){
  Hold 0x44 1100
  Press 0x4A 60
  Start-Sleep -Milliseconds 100
  Press 0x4B 60
  Start-Sleep -Milliseconds 180
  Shot ("combo-" + $i + "-a")
  Start-Sleep -Milliseconds 160
  Shot ("combo-" + $i + "-b")
  Note ("attempt " + $i + " done")
  Start-Sleep -Milliseconds 1300
}
Note 'combo sequence complete'