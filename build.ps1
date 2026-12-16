param(
    [string]$CCS = 'C:/ti/ccs1260/ccs',
    [string]$Version = '21.6.1.LTS'
)
$ErrorActionPreference = 'Stop'
$compiler = Join-Path $CCS "tools/compiler/ti-cgt-msp430_$Version"
$inc = Join-Path $CCS 'ccs_base/msp430/include'
$src = Join-Path $PSScriptRoot 'embedded_skills_series'
$out = Join-Path $PSScriptRoot 'build'
New-Item -ItemType Directory -Path $out -Force | Out-Null
Push-Location $out
try {
    $options = @(
        '-vmspx', '--data_model=restricted', '--use_hw_mpy=F5',
        "--include_path=$inc", "--include_path=$compiler/include",
        '--define=__MSP430FR6989__', '--define=_MPU_ENABLE',
        '--silicon_errata=CPU21', '--silicon_errata=CPU22', '--silicon_errata=CPU40',
        "$src/main.c", "$src/led.c", "$src/clocks.c", '-z',
        '-mfirmware.map', '--heap_size=160', '--stack_size=160', '--cinit_hold_wdt=on',
        "-i$inc", "-i$compiler/lib", '--define=_MPU_ENABLE', '--rom_model',
        '-o', 'firmware.out', "$src/lnk_msp430fr6989.cmd",
        "-i$inc/../lib/FR59xx", "-i$inc/../lib/5xx_6xx_FRxx",
        '--priority', '--reread_libs', '-llibmpu_init.a', '-llibmath.a', '-llibc.a'
    )
    & "$compiler/bin/cl430.exe" @options
    if ($LASTEXITCODE -ne 0) { throw 'MSP430 build failed' }
    if (-not (Select-String -LiteralPath firmware.map -Pattern '0000ffe8.*main.obj.*\.int44' -Quiet)) {
        throw 'Expected Timer_A0 CCR0 vector was not linked'
    }
    Write-Output 'Built firmware.out and verified the Timer_A0 vector at 0xFFE8.'
} finally {
    Pop-Location
}
