param(
  [string]$ProcName = 'UnrealEditor',
  [string]$OutDir = 'C:\work\fight3\14733\verification\screenshots',
  [string]$NoteFile = 'C:\work\fight3\14733\verification\difficulty-run.log'
)
Add-Type -AssemblyName System.Drawing
Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class FD {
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
function Press([int]$vk, [int]$ms = 90) {
  $scan = [FD]::MapVirtualKey([uint32]$vk, 0)
  [FD]::keybd_event([byte]$vk, [byte]$scan, 0, [UIntPtr]::Zero); Start-Sleep -Milliseconds $ms
  [FD]::keybd_event([byte]$vk, [byte]$scan, 2, [UIntPtr]::Zero)
  Note ("press vk=0x{0:X2}" -f $vk)
}
function Shot([string]$name) {
  $h = $script:Proc.MainWindowHandle
  $r = New-Object FD+RECT
  [void][FD]::GetWindowRect($h, [ref]$r)
  $w = $r.R - $r.L; $hh = $r.B - $r.T
  $bmp = New-Object System.Drawing.Bitmap $w, $hh
  $g = [System.Drawing.Graphics]::FromImage($bmp); $hdc = $g.GetHdc()
  $ok = [FD]::PrintWindow($h, $hdc, 2)
  $g.ReleaseHdc($hdc); $g.Dispose()
  $bmp.Save((Join-Path $OutDir ($name + '.png')), [System.Drawing.Imaging.ImageFormat]::Png); $bmp.Dispose()
  Note ("shot {0} ok={1} {2}x{3}" -f $name, $ok, $w, $hh)
}
$deadline = (Get-Date).AddSeconds(120)
while ((Get-Date) -lt $deadline) {
  $script:Proc = Get-Process -Name $ProcName -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
  if ($script:Proc) { break }
  Start-Sleep -Milliseconds 800
}
if (-not $script:Proc) { Note 'NO_WINDOW'; exit 2 }
[void][FD]::SetForegroundWindow($script:Proc.MainWindowHandle)
Start-Sleep -Seconds 6
$keys = @(0x31, 0x32, 0x33)
for ($i = 0; $i -lt 3; $i++) {
  Press 0x0D 120
  Start-Sleep -Milliseconds 900
  Press $keys[$i]
  Start-Sleep -Milliseconds 400
  Shot ("difficulty-" + ($i + 1) + "-select")
  Press 0x0D 120
  Start-Sleep -Milliseconds 3200
  Shot ("difficulty-" + ($i + 1) + "-fight")
  Press 0x1B 120
  Start-Sleep -Milliseconds 900
  Note ("round " + ($i + 1) + " done")
}
Note 'difficulty sequence complete'