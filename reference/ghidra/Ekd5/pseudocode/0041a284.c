/* Ghidra pseudocode, not original source. Address: 0041a284 */

undefined1 __cdecl FUN_0041a284(uint param_1)

{
  int iVar1;
  LPCSTR pCVar2;
  undefined1 local_80 [108];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048519c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00403320(&local_14);
  local_8 = 0;
  iVar1 = FUN_00418f5c(&local_14,(uint *)s_SVCMN_E5S_0048bc10,2);
  if (iVar1 == 0) {
    pCVar2 = (LPCSTR)FUN_00418ed4((uint *)s_SVCMN_E5S_0048bc10);
    FUN_004190bb(&local_14,pCVar2);
    _memset(local_80,0,0x6c);
    FUN_0041929a(&local_14,0,local_80,0x6c);
  }
  FUN_00419184(&local_14,param_1 & 0xff,local_80,1);
  FUN_004192c5(&local_14);
  local_8 = 0xffffffff;
  FUN_00418f49(&local_14);
  ExceptionList = local_10;
  return local_80[0];
}

