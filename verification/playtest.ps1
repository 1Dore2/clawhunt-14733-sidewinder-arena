param(
  [string]$ProcName = 'UnrealEditor',
  [string]$OutDir = 'C:\work\fight3\14733\verification\screenshots',
  [string]$NoteFile = 'C:\work\fight3\14733\verification\playtest-run.log'
)

$ErrorActionPreference = 'Continue'
if (!(Test-Path $OutDir)) { New-Item -ItemType Directory -Path $OutDir -Force | Out-Null }

Add-Type -AssemblyName System.Drawing
Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public static class FA {
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr hdc, uint flags);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h, int cmd);
  [DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, UIntPtr extra);
  [DllImport("user32.dll")] public static extern uint MapVirtualKey(uint code, uint type);
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }
}
"@

function Note([string]$s) {
  Add-Content -Path $NoteFile -Value ((Get-Date -Format 'HH:mm:ss.fff') + ' ' + $s) -Encoding UTF8
}

$script:Proc = $null

function Press([int]$vk, [int]$ms = 70) {
  $scan = [FA]::MapVirtualKey([uint32]$vk, 0)
  [FA]::keybd_event([byte]$vk, [byte]$scan, 0, [UIntPtr]::Zero)
  Start-Sleep -Milliseconds $ms
  [FA]::keybd_event([byte]$vk, [byte]$scan, 2, [UIntPtr]::Zero)
  Note ("press vk=0x{0:X2} ms={1}" -f $vk, $ms)
}

function Hold([int]$vk, [int]$ms) {
  $scan = [FA]::MapVirtualKey([uint32]$vk, 0)
  [FA]::keybd_event([byte]$vk, [byte]$scan, 0, [UIntPtr]::Zero)
  Start-Sleep -Milliseconds $ms
  [FA]::keybd_event([byte]$vk, [byte]$scan, 2, [UIntPtr]::Zero)
  Note ("hold vk=0x{0:X2} ms={1}" -f $vk, $ms)
}

function Hold2([int]$vk1, [int]$vk2, [int]$ms) {
  $s1 = [FA]::MapVirtualKey([uint32]$vk1, 0)
  $s2 = [FA]::MapVirtualKey([uint32]$vk2, 0)
  [FA]::keybd_event([byte]$vk1, [byte]$s1, 0, [UIntPtr]::Zero)
  [FA]::keybd_event([byte]$vk2, [byte]$s2, 0, [UIntPtr]::Zero)
  Start-Sleep -Milliseconds $ms
  [FA]::keybd_event([byte]$vk2, [byte]$s2, 2, [UIntPtr]::Zero)
  [FA]::keybd_event([byte]$vk1, [byte]$s1, 2, [UIntPtr]::Zero)
  Note ("hold2 vk1=0x{0:X2} vk2=0x{1:X2} ms={2}" -f $vk1, $vk2, $ms)
}

function Shot([string]$name) {
  $h = $script:Proc.MainWindowHandle
  $r = New-Object FA+RECT
  [void][FA]::GetWindowRect($h, [ref]$r)
  $w = $r.R - $r.L
  $hgt = $r.B - $r.T
  if ($w -le 0 -or $hgt -le 0) { Note ("shot {0} FAILED bad rect" -f $name); return }
  $bmp = New-Object System.Drawing.Bitmap $w, $hgt
  $g = [System.Drawing.Graphics]::FromImage($bmp)
  $hdc = $g.GetHdc()
  $ok = [FA]::PrintWindow($h, $hdc, 2)
  $g.ReleaseHdc($hdc)
  $g.Dispose()
  $path = Join-Path $OutDir ($name + '.png')
  $bmp.Save($path, [System.Drawing.Imaging.ImageFormat]::Png)
  $bmp.Dispose()
  Note ("shot {0} ok={1} {2}x{3}" -f $name, $ok, $w, $hgt)
}

function Focus {
  try {
    [void][FA]::ShowWindow($script:Proc.MainWindowHandle, 9)
    [void][FA]::SetForegroundWindow($script:Proc.MainWindowHandle)
  } catch { Note 'FOCUS_ERROR' }
}

Note '=== playtest start ==='
$deadline = (Get-Date).AddSeconds(180)
while ((Get-Date) -lt $deadline) {
  $script:Proc = Get-Process -Name $ProcName -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowHandle -ne 0 } | Select-Object -First 1
  if ($script:Proc) { break }
  Start-Sleep -Milliseconds 800
}
if (-not $script:Proc) { Note 'NO_WINDOW'; exit 2 }
Note ("window title='" + $script:Proc.MainWindowTitle + "' pid=" + $script:Proc.Id)
Focus
Start-Sleep -Seconds 10

# --- P-01 title screen ---
Shot '01-title'
Press 0x0D 160
Start-Sleep -Milliseconds 1500
Shot '02-select'

# --- P-02 selection changes ---
Press 0x44 120
Start-Sleep -Milliseconds 300
Press 0x51 120
Start-Sleep -Milliseconds 300
Press 0x32 120
Start-Sleep -Milliseconds 500
Shot '02b-select-changed'
Press 0x33 120
Start-Sleep -Milliseconds 400
Shot '02c-select-master'
Press 0x32 120
Start-Sleep -Milliseconds 300

# --- P-03 start match ---
Press 0x0D 160
Start-Sleep -Milliseconds 500
Shot '03-round-intro'
Start-Sleep -Milliseconds 2500
Shot '03b-fighting-start'

# --- P-04 walk and jump ---
Hold 0x44 1000
Start-Sleep -Milliseconds 200
Shot '04-walk-right'
Press 0x57 90
Start-Sleep -Milliseconds 260
Shot '04b-jump'
Press 0x4A 90
Start-Sleep -Milliseconds 500
Shot '04c-aerial'
Start-Sleep -Milliseconds 900

# --- P-05 light then heavy ---
Hold 0x44 500
Press 0x4A 80
Start-Sleep -Milliseconds 120
Press 0x4B 80
Start-Sleep -Milliseconds 200
Shot '05-light-heavy'
Start-Sleep -Milliseconds 700

# --- P-07 guard ---
Hold 0x53 1500
Shot '07-guard-hold'

# --- P-08 guard + throw ---
Hold2 0x53 0x55 200
Hold2 0x53 0x55 200
Start-Sleep -Milliseconds 500
Shot '08-throw'
Start-Sleep -Milliseconds 800

# --- P-09 meter and special ---
for ($i = 0; $i -lt 6; $i++) {
  Press 0x4A 70
  Start-Sleep -Milliseconds 380
  Press 0x4B 70
  Start-Sleep -Milliseconds 520
}
Shot '09a-meter'
Press 0x4C 90
Start-Sleep -Milliseconds 350
Shot '09b-special'
Start-Sleep -Milliseconds 900

# --- P-10 combo ---
Hold 0x44 300
Press 0x4A 80
Start-Sleep -Milliseconds 110
Press 0x4B 80
Start-Sleep -Milliseconds 180
Shot '10-combo'
Start-Sleep -Milliseconds 700

# --- P-11/P-12 fight until match over ---
for ($i = 0; $i -lt 40; $i++) {
  Hold 0x44 420
  Press 0x4A 70
  Start-Sleep -Milliseconds 150
  Press 0x4B 70
  Start-Sleep -Milliseconds 260
  Press 0x4C 70
  Start-Sleep -Milliseconds 300
  if ($i -eq 12) { Shot '11-mid-match' }
}
Shot '11b-late-match'
Start-Sleep -Seconds 2
Shot '12-result'
Start-Sleep -Milliseconds 600
Press 0x0D 160
Start-Sleep -Milliseconds 1200
Shot '12b-back-to-select'

# --- P-13 restart ---
Press 0x0D 160
Start-Sleep -Milliseconds 2600
Shot '13-restart'

# --- P-15 idle 60s ---
Start-Sleep -Seconds 64
Shot '15-idle-60s'
Note 'sequence complete'