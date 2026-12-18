/* Ghidra pseudocode, not original source. Address: 00443f51 */

void __thiscall FUN_00443f51(void *this,int param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *local_124;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485482;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  uVar1 = FUN_0043fc48(*(int **)(param_1 + 4));
  local_14 = CONCAT31(local_14._1_3_,(char)uVar1);
  FUN_0041fb35(local_118,(uint *)s_UNIT_SPC_E5_0048bbd0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar2);
  FUN_004192c5(local_118);
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  local_124 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x38a00,0,4);
  pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x43800,0,4);
  if (*(char *)(param_1 + 0xe) == '\x01') {
    FUN_0041ee53(0x30,0x30,(int)local_124,(int)pbVar4);
    local_124 = pbVar4;
  }
  FUN_00430a76(local_124,(int)pbVar3,0x30,0x30);
  FUN_0047467a(&DAT_004b69b0,8,1);
  FUN_0041e5db();
  FUN_00443aed(this,param_2,1);
  FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar3,
               param_1);
  FUN_0041e5f6();
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

