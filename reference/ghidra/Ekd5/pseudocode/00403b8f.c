/* Ghidra pseudocode, not original source. Address: 00403b8f */

void __fastcall FUN_00403b8f(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484f8c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar2 = FUN_0043fc48(*(int **)(param_1 + 0xc));
  local_14 = CONCAT31(local_14._1_3_,(char)uVar2);
  uVar1 = FUN_0043e320(*(int *)(param_1 + 0xc));
  puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_0041fb35(local_118,(uint *)s_UNIT_ATK_E5_0048bbc0);
  puVar4 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar4);
  FUN_004192c5(local_118);
  switch(uVar1) {
  case 0:
    puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xa900,0,4);
    FUN_0047fcfd(puVar6,puVar3,0x4000);
    break;
  case 1:
    iVar5 = FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
    FUN_0041ee53(0x40,0x100,iVar5,(int)puVar3);
    break;
  case 2:
    puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
    FUN_0047fcfd(puVar6,puVar3,0x4000);
    break;
  case 3:
    puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
    FUN_0047fcfd(puVar6,puVar3,0x4000);
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

