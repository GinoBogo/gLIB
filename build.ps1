
$env:Path += ";C:/msys64/mingw64/bin"

Clear-Host

#. "./clean.ps1"

#Start-Sleep -Milliseconds 800

New-Item -ItemType Directory -Force -Path ./build

Set-Location ./build

$buildType = "Release"
if ($($args.count) -gt 0) {
    $buildType = $args[0]
}

cmake.exe ../ -G "Ninja" -DCMAKE_BUILD_TYPE=$buildType -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

ninja.exe --config $buildType

# Only copy compile_commands.json if it doesn't exist in parent directory or is different
if (Test-Path "compile_commands.json") {
    if (-not (Test-Path "../compile_commands.json")) {
        Copy-Item -Path "compile_commands.json" -Destination "../"
    }
}

Write-Output '... Done!'

# -----------------------------------------------------------------------------
# End of File
