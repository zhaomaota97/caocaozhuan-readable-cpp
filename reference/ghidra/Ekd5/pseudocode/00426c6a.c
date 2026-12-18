/* Ghidra pseudocode, not original source. Address: 00426c6a */

void __cdecl FUN_00426c6a(uint param_1,uint param_2)

{
  uint uVar1;
  undefined1 *puVar2;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004852bc;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  uVar1 = (param_1 & 0xffff) << 1;
  DAT_0048baec = 0xffff;
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4a8,(param_2 & 0xffff) * 0x3c000,0,4);
  FUN_0041fb35(local_114,(uint *)s_PMAPOBJ_E5_0048bb70);
  FUN_0041fc89(local_114,uVar1 & 0xffff,puVar2 + 0x1e000);
  FUN_0041fc89(local_114,(uVar1 & 0xffff) + 1,puVar2);
  FUN_004192c5(local_114);
  FUN_0041ee53(0x30,0x500,(int)puVar2,(int)(puVar2 + 0x2d000));
  FUN_0041ee53(0x30,0x500,(int)(puVar2 + 0x1e000),(int)(puVar2 + 0xf000));
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

