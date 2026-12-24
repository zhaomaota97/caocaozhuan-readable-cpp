/* Ghidra pseudocode, not original source. Address: 10011199 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

undefined4 FUN_10011199(uint *param_1,undefined4 *param_2)

{
  uint uVar1;
  HANDLE hFile;
  BOOL BVar2;
  DWORD DVar3;
  __acrt_ptd *p_Var4;
  undefined4 uVar5;
  void *local_14;
  
  uVar5 = 0;
  FUN_100106a4(*param_1);
  uVar1 = *(uint *)*param_2;
  if ((*(byte *)((&DAT_1001f460)[(int)uVar1 >> 6] + 0x28 + (uVar1 & 0x3f) * 0x38) & 1) != 0) {
    hFile = (HANDLE)FUN_1001077b(uVar1);
    BVar2 = FlushFileBuffers(hFile);
    if (BVar2 != 0) goto LAB_10011209;
    DVar3 = GetLastError();
    p_Var4 = FUN_1000a946();
    *(DWORD *)p_Var4 = DVar3;
  }
  p_Var4 = FUN_1000a95b();
  *(undefined4 *)p_Var4 = 9;
  uVar5 = 0xffffffff;
LAB_10011209:
  FUN_1001122f();
  ExceptionList = local_14;
  return uVar5;
}

