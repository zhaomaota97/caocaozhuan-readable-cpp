/* Ghidra pseudocode, not original source. Address: 1000c020 */


LPVOID __cdecl FUN_1000c020(uint param_1,uint param_2)

{
  bool bVar1;
  int iVar2;
  undefined3 extraout_var;
  LPVOID pvVar3;
  __acrt_ptd *p_Var4;
  SIZE_T dwBytes;
  
  if ((param_1 == 0) || (param_2 <= 0xffffffe0 / param_1)) {
    dwBytes = param_1 * param_2;
    if (param_1 * param_2 == 0) {
      dwBytes = 1;
    }
    do {
      pvVar3 = HeapAlloc(DAT_1001f85c,8,dwBytes);
      if (pvVar3 != (LPVOID)0x0) {
        return pvVar3;
      }
      iVar2 = FUN_1000e830();
    } while ((iVar2 != 0) && (bVar1 = FUN_10008e50(dwBytes), CONCAT31(extraout_var,bVar1) != 0));
  }
  p_Var4 = FUN_1000a95b();
  *(undefined4 *)p_Var4 = 0xc;
  return (LPVOID)0x0;
}

