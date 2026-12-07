# Сборка всех программ варианта 14 под Windows (MSYS2 + MS-MPI).
$ErrorActionPreference = 'Stop'
Set-Location -LiteralPath $PSScriptRoot

$mpicxx = (Get-Command mpicxx.exe -ErrorAction Stop).Source
$root = $PSScriptRoot
$files = Get-ChildItem 1M, 2M, 3M, 4M, 5M -Filter *.cpp -File | Sort-Object FullName

foreach ($f in $files) {
    $rel = $f.FullName.Substring($root.Length + 1)
    $out = [IO.Path]::ChangeExtension($rel, '.exe')
    Write-Host "== $rel"
    & $mpicxx -std=c++17 -O2 -Wall -Wextra $rel -o $out
    if ($LASTEXITCODE -ne 0) {
        throw "Compilation failed: $rel"
    }
}

Write-Host "OK: $($files.Count) programs built"
