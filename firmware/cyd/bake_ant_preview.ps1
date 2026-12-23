param(
    [string]$ImagePath = "$PSScriptRoot/../../goblin-sprite-test/goblin-guard.png",
    [string]$ActionPath = "$PSScriptRoot/../../goblin-sprite-test/goblin-guard-actions.png"
)

Add-Type -AssemblyName System.Drawing
$image = [Drawing.Bitmap]::new((Resolve-Path -LiteralPath $ImagePath).Path)
$action = [Drawing.Bitmap]::new((Resolve-Path -LiteralPath $ActionPath).Path)
try {
    $width = 72
    $height = 60
    $transparent = 0xf81f
    $lines = [Collections.Generic.List[string]]::new()
    $lines.AddRange([string[]]@(
        '#pragma once', '', '#include <Arduino.h>', '',
        '// Generated from the Guard preview by bake_ant_preview.ps1.',
        'constexpr uint16_t petTransparent = 0xf81f;',
        "constexpr int petArtWidth = $width, petArtHeight = $height;",
        'const uint16_t petArt[2][petArtWidth * petArtHeight] PROGMEM = {'
    ))
    foreach ($raised in $false, $true) {
        $lines.Add('    {')
        for ($y = 0; $y -lt $height; $y++) {
            $row = foreach ($x in 0..($width - 1)) {
                $sourceY = $y - 6
                $value = $transparent
                if ($sourceY -ge 0) {
                    $color = [Drawing.Color]::Transparent
                    if ($raised) {
                        $sampleX = 495 + 7 * $x
                        if ($sampleX -ge 580 -and $sampleX -lt 990) {
                            $color = $action.GetPixel($sampleX, 97 + [int][Math]::Floor(($sourceY + 0.5) * 361 / 54))
                        }
                    } elseif ($x -in 15..56) {
                        $color = $image.GetPixel(350 + [int][Math]::Floor(($x - 14.5) * 600 / 42),
                                                 219 + [int][Math]::Floor(($sourceY + 0.5) * 741 / 54))
                    }
                    if ($color.A -ge 128) {
                        $red = [int]$color.R
                        $green = [int]$color.G
                        $blue = [int]$color.B
                        # Keep the steel neutral at portrait size and lift the olive skin.
                        if ($blue - $red -ge 10 -and $blue -ge $green) {
                            $steel = [int](($red + 2 * $green + $blue) / 4)
                            $red = $steel
                            $green = $steel
                            $blue = $steel
                        } elseif ($green -gt $blue + 24 -and $green -ge $red) {
                            $green = [Math]::Min(255, $green + 18)
                        }
                        $value = (($red -shr 3) -shl 11) -bor (($green -shr 2) -shl 5) -bor ($blue -shr 3)
                        if ($value -eq $transparent) { $value = 0xf81e }
                    }
                }
                # Both poses share a helmet anchor and a planted baseline.
                $antennaY = $y - 2
                $tip = ($antennaY -in 0..1 -and $x -in 33,34,39,40)
                $stem = ($antennaY -in 2..3 -and $x -in 34,39) -or
                        ($antennaY -in 4..7 -and $x -in 35,38)
                if ($tip -or $stem) { $value = 0x18c3 }
                if ($antennaY -lt 0) { $value = $transparent }
                '0x{0:x4}' -f $value
            }
            for ($offset = 0; $offset -lt $width; $offset += 12) {
                $lines.Add('        ' + ($row[$offset..($offset + 11)] -join ', ') + ',')
            }
        }
        $lines.Add('    },')
    }
    $lines.Add('};')
    $lines | Set-Content -LiteralPath "$PSScriptRoot/include/camp_ant_preview_art.h" -Encoding ascii
} finally {
    $action.Dispose()
    $image.Dispose()
}

