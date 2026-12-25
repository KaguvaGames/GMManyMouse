# Input made by a program, for the autotest's "injected input" part (Raw Input gives it no device): every 400 ms F13 (a key no
# program uses) down and up, and a mouse move of 3 pixels right and back, with SendInput. It never clicks or scrolls, so it
# can't do anything to another program on a shared PC. Started by gmm_run.ps1 in the desktop session.
param([string]$Log = "$env:TEMP\gmm_helper.log", [double]$Minutes = 3)
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class GmmInput {
    [StructLayout(LayoutKind.Sequential)] struct MOUSEINPUT { public int dx, dy; public uint data, flags, time; public IntPtr extra; }
    [StructLayout(LayoutKind.Sequential)] struct KEYBDINPUT { public ushort vk, scan; public uint flags, time; public IntPtr extra; }
    [StructLayout(LayoutKind.Explicit)] struct UNION { [FieldOffset(0)] public MOUSEINPUT mi; [FieldOffset(0)] public KEYBDINPUT ki; }
    [StructLayout(LayoutKind.Sequential)] struct INPUT { public uint type; public UNION u; }
    [DllImport("user32.dll", SetLastError = true)] static extern uint SendInput(uint n, INPUT[] inputs, int size);
    static uint Send(INPUT i) { return SendInput(1, new INPUT[] { i }, Marshal.SizeOf(typeof(INPUT))); }
    public static uint Key(ushort vk, bool up) { var i = new INPUT(); i.type = 1; i.u.ki.vk = vk; i.u.ki.flags = up ? 2u : 0u; return Send(i); }
    public static uint Move(int dx, int dy) { var i = new INPUT(); i.type = 0; i.u.mi.dx = dx; i.u.mi.dy = dy; i.u.mi.flags = 1; return Send(i); }
}
'@
$end = (Get-Date).AddMinutes($Minutes)
$n = 0
"helper started $(Get-Date -Format o)" | Out-File $Log -Encoding utf8
while ((Get-Date) -lt $end) {
    $sent = [GmmInput]::Key(0x7C, $false) + [GmmInput]::Key(0x7C, $true) + [GmmInput]::Move(3, 0) + [GmmInput]::Move(-3, 0)
    $n++
    if ($n -le 3 -or $n % 50 -eq 0) { "round $n sent $sent of 4" | Out-File $Log -Append -Encoding utf8 }
    Start-Sleep -Milliseconds 400
}
"helper done after $n rounds" | Out-File $Log -Append -Encoding utf8
