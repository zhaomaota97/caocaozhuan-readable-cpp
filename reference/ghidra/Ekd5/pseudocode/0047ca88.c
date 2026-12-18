/* Ghidra pseudocode, not original source. Address: 0047ca88 */

int __cdecl FUN_0047ca88(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = DAT_004bc028;
  DAT_004bd044 = DAT_004bc028;
  (&DAT_004b9220)[DAT_004bc028] = 0xffffffff;
  (&DAT_004bbe80)[iVar1] = param_1;
  FUN_0047ee0d(param_2,param_3);
  FUN_0047ec82(param_2,param_3,(-(uint)(param_4 != 0) & 0xffff8001) + 0x8000);
  iVar1 = DAT_004bc028;
  DAT_004bc028 = DAT_004bc028 + 1;
  return iVar1;
}

