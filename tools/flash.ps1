$ErrorActionPreference = 'Stop'

# Cyber Tank - Windows one-click flasher
# 只调用仓库自带的 esptool.exe，不联网，不读取或上传任何 Wi-Fi 密码。

$root = Split-Path -Parent $PSScriptRoot
$firmware = Join-Path $root 'firmware\CyberTank-v3-16MB.bin'
$sums = Join-Path $root 'firmware\SHA256SUMS.txt'
$esptool = Join-Path $root 'tools\esptool.exe'

try {
  [Console]::OutputEncoding = [System.Text.Encoding]::UTF8
} catch {
}

Write-Host ''
Write-Host '==============================================' -ForegroundColor DarkCyan
Write-Host '  Cyber Tank 赛博鱼缸 - 一键烧录' -ForegroundColor Cyan
Write-Host '==============================================' -ForegroundColor DarkCyan
Write-Host ''

if (-not (Test-Path -LiteralPath $esptool)) {
  Write-Host "找不到烧录工具：$esptool" -ForegroundColor Red
  Write-Host '请确认下载/解压了完整仓库，不要只拿一个 bat 文件。'
  exit 1
}
if (-not (Test-Path -LiteralPath $firmware)) {
  Write-Host "找不到固件：$firmware" -ForegroundColor Red
  Write-Host '请确认下载/解压了完整仓库，firmware 目录要保留。'
  exit 1
}

# 先核对文件，防止下载不完整或被替换。
if (Test-Path -LiteralPath $sums) {
  $line = Get-Content -LiteralPath $sums | Where-Object { $_ -match 'CyberTank-v3-16MB\.bin\s*$' } | Select-Object -First 1
  if ($line) {
    $expected = (($line -split '\s+')[0]).ToLowerInvariant()
    $actual = (Get-FileHash -LiteralPath $firmware -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($expected -and $actual -ne $expected) {
      Write-Host '固件校验失败，文件可能下载不完整。' -ForegroundColor Red
      Write-Host "期望 SHA-256：$expected"
      Write-Host "实际 SHA-256：$actual"
      Write-Host '请重新下载整个仓库，不要继续烧录。'
      exit 2
    }
    Write-Host "固件校验通过：$($actual.Substring(0, 16))..." -ForegroundColor DarkGray
  }
}

Write-Host ''
Write-Host '操作前确认：' -ForegroundColor Yellow
Write-Host '  1. 屏幕 VCC、BL 接 3V3，GND 接 GND；5V 针脚空着不接。'
Write-Host '  2. USB-C 数据线插开发板的 COM 口，不是 USB-OTG。'
Write-Host '  3. 先拔掉 USB 再检查接线。'
Write-Host ''

# 只列出当前真正存在、非蓝牙的串口。
$portNames = @()
try {
  $portNames = @([System.IO.Ports.SerialPort]::GetPortNames())
} catch {
  $portNames = @()
}

$descriptions = @{}
$bluetoothPorts = @{}
try {
  $pnp = Get-CimInstance Win32_PnPEntity -ErrorAction Stop | Where-Object { $_.Name -match '\(COM\d+\)' }
  foreach ($d in $pnp) {
    if ($d.Name -match '\((COM\d+)\)') {
      $port = $Matches[1]
      $descriptions[$port] = $d.Name
      if ($d.Name -match '蓝牙|Bluetooth|Standard Serial over Bluetooth' -or $d.DeviceID -match '^BTHENUM') {
        $bluetoothPorts[$port] = $true
      }
    }
  }
} catch {
  # 老系统/受限环境没有 CIM 时，仍然可以用端口名列表。
}

$candidates = @()
foreach ($name in ($portNames | Sort-Object -Unique)) {
  if ($name -match '^COM\d+$') {
    if ($bluetoothPorts.ContainsKey($name)) { continue }
    $desc = if ($descriptions.ContainsKey($name)) { $descriptions[$name] } else { '串口设备' }
    if ($desc -notmatch '蓝牙|Bluetooth') {
      $candidates += [pscustomobject]@{ Port = $name; Name = $desc }
    }
  }
}
$candidates = @($candidates | Sort-Object { [int]($_.Port -replace 'COM','') })

if ($candidates.Count -eq 0) {
  Write-Host '没有找到可用的 USB 串口。' -ForegroundColor Red
  Write-Host ''
  Write-Host '请按顺序排查：'
  Write-Host '  1. 换一根确定能传数据的 USB-C 线（只充电的线不行）。'
  Write-Host '  2. 确认插的是板子上的 COM 口，不是 USB-OTG。'
  Write-Host '  3. 打开设备管理器 → 端口（COM 和 LPT），看有没有 USB-SERIAL CH343 / CH340 / CP2102 / USB JTAG。'
  Write-Host '  4. 没有设备：安装对应串口驱动；或按住 BOOT → 按一下 RST → 松开 BOOT 后再运行本脚本。'
  Write-Host '  5. 关掉 Arduino 串口监视器和其他串口软件。'
  exit 3
}

Write-Host '检测到这些串口：' -ForegroundColor Cyan
for ($i = 0; $i -lt $candidates.Count; $i++) {
  Write-Host ("  [{0}] {1}  {2}" -f ($i + 1), $candidates[$i].Port, $candidates[$i].Name)
}
Write-Host ''

$selected = $null
if ($candidates.Count -eq 1) {
  $selected = $candidates[0]
  Write-Host "只找到一个可用串口，使用 $($selected.Port)。" -ForegroundColor Green
} else {
  Write-Host '你同时有多个串口。通常是名字里带 USB-SERIAL / CH343 / CH340 / CP2102 / USB JTAG 的那个。' -ForegroundColor Yellow
  while ($true) {
    $prompt = '请输入编号（1-{0}）' -f $candidates.Count
    $answer = Read-Host $prompt
    $n = 0
    if ([int]::TryParse($answer, [ref]$n) -and $n -ge 1 -and $n -le $candidates.Count) {
      $selected = $candidates[$n - 1]
      break
    }
    Write-Host '编号无效，请重新输入。' -ForegroundColor Red
  }
}

Write-Host ''
Write-Host "开始烧录到 $($selected.Port) ..." -ForegroundColor Cyan
Write-Host '请勿拔线；通常需要 10～30 秒。'
Write-Host ''

& $esptool --chip esp32s3 --port $selected.Port --baud 921600 --before default_reset --after hard_reset write_flash -z 0x0 $firmware
$code = $LASTEXITCODE

Write-Host ''
if ($code -eq 0) {
  Write-Host '烧录成功！' -ForegroundColor Green
  Write-Host '请按一下板子上的 RST 键。'
  Write-Host ''
  Write-Host '接着：手机连接热点 CyberTank-Setup → 打开 http://192.168.4.1 → 保存 2.4GHz Wi-Fi。'
  Write-Host '详细步骤：https://github.com/zhen-1100/cyber-tank/blob/main/QUICKSTART.md'
} else {
  Write-Host "烧录未完成（esptool 退出码 $code）。" -ForegroundColor Red
  Write-Host '请检查：串口是否选对、是否被串口监视器占用、USB 线是否能传数据。'
  Write-Host '也可以按住 BOOT → 按一下 RST → 松开 BOOT，再重新运行 flash.bat。'
  Write-Host '如果仍然失败，看这里的排障：https://github.com/zhen-1100/cyber-tank/blob/main/docs/troubleshooting.md'
}
exit $code
