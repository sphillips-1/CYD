param(
    [Parameter(Mandatory)]
    [ValidatePattern('^COM[0-9]+$')]
    [string]$Port,
    [string]$Username,
    [string]$ExpectedUsbSerial
)

$ErrorActionPreference = 'Stop'
if (!$Username) { $Username = (Read-Host 'Authentik username').Trim() }
if ($username -notmatch '^[^:\s]+$') {
    throw 'Enter the account username without spaces or a colon.'
}
$secret = Read-Host 'Authentik app password' -AsSecureString
$pointer = [Runtime.InteropServices.Marshal]::SecureStringToBSTR($secret)
$serial = [System.IO.Ports.SerialPort]::new($Port, 115200)
try {
    $password = [Runtime.InteropServices.Marshal]::PtrToStringBSTR($pointer).Trim()
    if (!$password) {
        throw 'No app password was entered. Paste the generated App Password at the masked prompt.'
    }
    if ($password -match '[\r\n]') {
        throw 'The password contains multiple lines. Copy just the generated App Password.'
    }
    if ([Text.Encoding]::UTF8.GetByteCount("CAMP-AUTH ${username}:${password}") -gt 240) {
        throw 'The credential exceeds the USB input limit. Copy just the generated App Password.'
    }
    $request = [Net.HttpWebRequest]::Create('https://goblin.shelfgoblin.dev/api/v1/camp?dungeon=true')
    $request.AllowAutoRedirect = $false
    $request.Timeout = 8000
    $request.Headers['Authorization'] = 'Basic ' + [Convert]::ToBase64String(
        [Text.Encoding]::UTF8.GetBytes("${username}:${password}"))
    try {
        $response = $request.GetResponse()
        try {
            if ([int]$response.StatusCode -ne 200 -or $response.ContentType -notlike 'application/json*') {
                throw 'Camp redirected the request to sign-in. Check the Authentik username and app password.'
            }
        } finally {
            $response.Dispose()
        }
    } catch [Net.WebException] {
        if ($_.Exception.Response) {
            $status = [int]$_.Exception.Response.StatusCode
            $_.Exception.Response.Dispose()
            throw "Camp rejected the credential (HTTP $status). Check the Authentik username, app password, and Camp access."
        }
        throw 'Could not reach Camp to verify the credential.'
    }
    Write-Output 'Camp sign-in verified. Saving to the controller.'
    if ($ExpectedUsbSerial) {
        $device = Get-PnpDevice -PresentOnly -Class Ports | Where-Object {
            $_.FriendlyName.EndsWith("($Port)") -and
            (Get-PnpDeviceProperty -InstanceId $_.InstanceId -KeyName DEVPKEY_Device_Parent).Data.EndsWith("\$ExpectedUsbSerial", [StringComparison]::OrdinalIgnoreCase)
        }
        if (!$device) { throw 'USB device changed. Check the controller and port.' }
    }
    $serial.Open()
    Start-Sleep -Seconds 3
    $serial.DiscardInBuffer()
    $serial.Write("CAMP-AUTH ${username}:${password}`n")
    $serial.ReadTimeout = 5000
    do {
        $reply = $serial.ReadLine().Trim()
    } until ($reply -in 'Camp credential saved', 'Camp credential could not be saved')
    if ($reply -ne 'Camp credential saved') {
        throw $reply
    }
    Write-Output $reply
} finally {
    $serial.Dispose()
    $password = $null
    [Runtime.InteropServices.Marshal]::ZeroFreeBSTR($pointer)
    $secret.Dispose()
}
