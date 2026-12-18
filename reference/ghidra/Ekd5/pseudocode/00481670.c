/* Ghidra pseudocode, not original source. Address: 00481670 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_00481670(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  undefined4 *puVar1;
  undefined4 *puVar2;
  UINT uExitCode;
  
  if (DAT_004bcc94 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  _DAT_004bcc90 = 1;
  DAT_004bcc8c = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_004bd890 != (undefined4 *)0x0) &&
       (puVar2 = (undefined4 *)(DAT_004bd88c + -4), puVar1 = DAT_004bd890, DAT_004bd890 <= puVar2))
    {
      do {
        if ((code *)*puVar2 != (code *)0x0) {
          (*(code *)*puVar2)();
          puVar1 = DAT_004bd890;
        }
        puVar2 = puVar2 + -1;
      } while (puVar1 <= puVar2);
    }
    FUN_00481720((undefined4 *)&DAT_0048b130,(undefined4 *)&DAT_0048b134);
  }
  FUN_00481720((undefined4 *)&DAT_0048b138,(undefined4 *)&DAT_0048b140);
  if (param_3 == 0) {
    DAT_004bcc94 = 1;
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  return;
}

