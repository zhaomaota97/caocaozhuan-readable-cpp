[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [string] $PipeName,
    [Parameter(Mandatory = $true)]
    [string] $ReadyFile,
    [Parameter(Mandatory = $true)]
    [string] $ControlScript
)

$ErrorActionPreference = 'Stop'
Remove-Item Env:CAOCAO_CONTROL_ACTIVATE -ErrorAction SilentlyContinue

function New-ControlPipe {
    return [IO.Pipes.NamedPipeServerStream]::new(
        $PipeName,
        [IO.Pipes.PipeDirection]::InOut,
        1,
        [IO.Pipes.PipeTransmissionMode]::Byte,
        [IO.Pipes.PipeOptions]::None)
}

$pipe = New-ControlPipe
$readyDocument = [ordered] @{
    processId = $PID
    pipeName = $PipeName
}
[IO.File]::WriteAllText(
    $ReadyFile,
    ($readyDocument | ConvertTo-Json -Compress) + [Environment]::NewLine,
    [Text.UTF8Encoding]::new($false))

try {
    while ($true) {
        $pipe.WaitForConnection()
        $reader = [IO.StreamReader]::new(
            $pipe, [Text.UTF8Encoding]::new($false), $false, 4096, $true)
        $writer = [IO.StreamWriter]::new(
            $pipe, [Text.UTF8Encoding]::new($false), 4096, $true)
        try {
            $requestLine = $reader.ReadLine()
            if ([string]::IsNullOrWhiteSpace($requestLine)) {
                throw 'persistent control request is empty'
            }
            $request = $requestLine | ConvertFrom-Json
            $arguments = @{
                ProcessId = [int] $request.ProcessId
                ControlId = [int] $request.ControlId
                WindowMatchControlId = [int] $request.WindowMatchControlId
                WindowHandle = [UInt64] $request.WindowHandle
                Message = [int] $request.Message
                WParam = [uint32] $request.WParam
                LParam = [int] $request.LParam
                TimeoutMilliseconds = [int] $request.TimeoutMilliseconds
                ClickHoldMilliseconds = [int] $request.ClickHoldMilliseconds
                MoveBeforeClickDelayMilliseconds =
                    [int] $request.MoveBeforeClickDelayMilliseconds
            }
            foreach ($switchName in @(
                    'Post', 'Activate', 'Focus', 'GetActive', 'MoveCursor',
                    'LeftClick', 'MoveBeforeClick', 'PostMoveBeforeClick',
                    'PhysicalClick', 'DoubleClick', 'PrintResult',
                    'AllowMissing')) {
                if ([bool] $request.$switchName) {
                    $arguments[$switchName] = $true
                }
            }
            if (-not [string]::IsNullOrEmpty([string] $request.ResultFile)) {
                $arguments.ResultFile = [string] $request.ResultFile
            }
            $workerResult = [string] (@(
                & $ControlScript -Worker -Embedded @arguments) |
                Select-Object -Last 1)
            $failed = [string]::IsNullOrEmpty($workerResult) -or
                $workerResult -match ('control-not-found|send-failed|' +
                    'process-open-failed|allocation-failed|write-failed|' +
                    'read-failed')
            $response = [ordered] @{
                workerResult = $workerResult
                failed = $failed
            }
            $writer.WriteLine(($response | ConvertTo-Json -Compress))
            $writer.Flush()
        } catch {
            $response = [ordered] @{
                workerResult = ''
                failed = $true
                error = $_.Exception.Message
            }
            try {
                $writer.WriteLine(($response | ConvertTo-Json -Compress))
                $writer.Flush()
            } catch {
            }
        } finally {
            $reader.Dispose()
            $writer.Dispose()
            $pipe.Dispose()
            $pipe = New-ControlPipe
        }
    }
} finally {
    $pipe.Dispose()
}
