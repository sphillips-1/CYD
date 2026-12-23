# Provision only the Waveshare Cat. Windows DPAPI binds the key to this account.
$ErrorActionPreference = 'Stop'
$mac = 'B8:1F:3F:C8:33:28'
function Get-CatPort {
    foreach ($device in (Get-PnpDevice -Class Ports -PresentOnly -ErrorAction SilentlyContinue)) {
        $parent = (Get-PnpDeviceProperty -InstanceId $device.InstanceId -KeyName DEVPKEY_Device_Parent).Data
        if ($parent.EndsWith("\$mac", [StringComparison]::OrdinalIgnoreCase) -and
            $device.FriendlyName -match '\((COM\d+)\)$') { return $Matches[1] }
    }
}
$port = Get-CatPort
if (!$port) { throw 'Waveshare Cat is not connected over USB.' }
$path = Join-Path $PSScriptRoot '../../.pio/lcd2-b81f3fc83328.ota-key.dpapi'
if (!(Test-Path -LiteralPath $path)) {
    $bytes = [byte[]]::new(32)
    [Security.Cryptography.RandomNumberGenerator]::Fill($bytes)
    $encoded = ConvertTo-SecureString ([Convert]::ToHexString($bytes).ToLowerInvariant()) -AsPlainText -Force | ConvertFrom-SecureString
    [IO.File]::WriteAllText($path, $encoded)
}
$secret = ConvertTo-SecureString ([IO.File]::ReadAllText($path))
$key = [Net.NetworkCredential]::new('', $secret).Password
if ($key -cnotmatch '^[a-f0-9]{64}$') { throw 'Invalid stored OTA key' }
$probe = & "$HOME/.platformio/penv/Scripts/python.exe" "$HOME/.platformio/packages/tool-esptoolpy/esptool.py" --chip esp32s3 --port $port --after watchdog_reset read_mac
if ($LASTEXITCODE -or !($probe -match "MAC: $mac")) { throw 'Cat MAC verification failed' }
$serial = [IO.Ports.SerialPort]::new($port,115200)
try {
    $timer = [Diagnostics.Stopwatch]::StartNew()
    while (!$serial.IsOpen -and $timer.ElapsedMilliseconds -lt 1200) {
        try { $serial.Open() } catch { Start-Sleep -Milliseconds 40 }
    }
    if (!$serial.IsOpen) { throw 'USB did not reopen after reset' }
    $serial.DtrEnable = $true
    $serial.ReadTimeout = 3000
    Start-Sleep -Milliseconds 400
    $serial.Write("CYD-OTA $key`n")
    $null = $serial.ReadTo('CYD OTA credential saved')
    Write-Output "Cat OTA key confirmed on $port"
} finally {
    $serial.Dispose()
    $secret.Dispose()
    $key = $null
}


