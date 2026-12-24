/* Ghidra pseudocode, not original source. Address: 10003424 */


void __cdecl thunk_FUN_1000a970(LPVOID param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  uint uVar3;
  __acrt_ptd *p_Var4;
  
  if (param_1 != (LPVOID)0x0) {
    BVar1 = HeapFree(DAT_1001f85c,0,param_1);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
      uVar3 = FUN_1000a8a0(DVar2);
      p_Var4 = FUN_1000a95b();
      *(uint *)p_Var4 = uVar3;
    }
  }
  return;
}

