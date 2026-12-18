/* Ghidra pseudocode, not original source. Address: 0043378d */

void __cdecl FUN_0043378d(uint param_1)

{
  undefined4 in_EAX;
  int iVar1;
  undefined1 local_8 [4];
  
  FUN_0044fa1f((undefined2 *)local_8,CONCAT22((short)((uint)in_EAX >> 0x10),(short)param_1));
  local_8._0_2_ = local_8._1_2_;
  iVar1 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  *(undefined1 *)(iVar1 + 8000 + (param_1 & 0xff) + (param_1 >> 8 & 0xff) * (uint)DAT_004b422c) =
       0xff;
  FUN_00453b48(&DAT_004b4250,local_8[0],local_8[1],1,1);
  return;
}

