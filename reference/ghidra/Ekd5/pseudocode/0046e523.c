/* Ghidra pseudocode, not original source. Address: 0046e523 */

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void __thiscall FUN_0046e523(void *this,int param_1,HWND param_2)

{
  HWND pHVar1;
  int iVar2;
  DWORD dwThreadId;
  code *lpfn;
  int **lParam;
  HWND local_10;
  int *local_8;
  
  if (param_1 != 0) {
    *(int *)((int)this + 0x10) = param_1;
    local_8 = FUN_0046e7e6((int)param_2);
    if (local_8 == (int *)0x0) {
      iVar2 = FUN_0046e9f9(param_2);
      if (iVar2 == 0) {
        lParam = &local_8;
        lpfn = FUN_0046e5ff;
        local_8 = this;
        dwThreadId = GetWindowThreadProcessId(param_2,(LPDWORD)0x0);
        EnumThreadWindows(dwThreadId,lpfn,(LPARAM)lParam);
        local_10 = param_2;
        while( true ) {
          pHVar1 = GetParent(local_10);
          if (pHVar1 == (HWND)0x0) break;
          local_10 = GetParent(local_10);
        }
        FUN_0046e70c(local_8,local_10);
      }
      else {
        FUN_0046e70c(this,param_2);
      }
    }
    else {
      do {
        pHVar1 = (HWND)FUN_00472c90((int)local_8);
        local_8 = FUN_0046e7e6((int)pHVar1);
      } while (local_8 != (int *)0x0);
      FUN_0046e70c(this,pHVar1);
    }
  }
  return;
}

