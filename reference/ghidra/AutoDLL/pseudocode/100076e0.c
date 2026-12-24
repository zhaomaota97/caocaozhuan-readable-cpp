/* Ghidra pseudocode, not original source. Address: 100076e0 */


int __fastcall FUN_100076e0(int *param_1)

{
  int iVar1;
  __acrt_ptd *p_Var2;
  int *local_8;
  
  if (*param_1 == 0) {
    local_8 = param_1;
    local_8 = (int *)GetLastError();
    if ((char)param_1[2] == '\0') {
      param_1[1] = 0;
      iVar1 = 0;
      *(undefined1 *)(param_1 + 2) = 1;
    }
    else {
      iVar1 = param_1[1];
    }
    p_Var2 = FUN_1000a3c3(&local_8,iVar1);
    *param_1 = (int)p_Var2;
    SetLastError((DWORD)local_8);
    if (p_Var2 == (__acrt_ptd *)0x0) {
                    /* WARNING: Subroutine does not return */
      _abort();
    }
  }
  return *param_1;
}

