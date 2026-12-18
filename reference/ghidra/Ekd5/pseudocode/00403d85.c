/* Ghidra pseudocode, not original source. Address: 00403d85 */

void __thiscall FUN_00403d85(void *this,uint param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484fa2;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar2 = FUN_0043fc48((int *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
  local_14 = CONCAT31(local_14._1_3_,(char)uVar2);
  uVar1 = FUN_0043e320((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
  puVar3 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_0041fb35(local_118,(uint *)s_UNIT_SPC_E5_0048bbd0);
  puVar4 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar4);
  FUN_004192c5(local_118);
  if ((*(int *)((int)this + (param_1 & 0xff) * 4 + 0x84) == 0) &&
     (*(int *)((int)this + (param_1 & 0xff) * 4 + 0x254) == 0)) {
    switch(uVar1) {
    case 0:
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7200,0,4);
      FUN_0047fcfd(puVar5,puVar3,0x900);
      *(undefined4 *)((int)this + 0x60c) = 0;
      *(undefined4 *)((int)this + 0x610) = 8;
      break;
    case 1:
      iVar6 = FUN_0047fa40(&DAT_004ae4c8,0x7b00,0,4);
      FUN_0041ee53(0x30,0x30,iVar6,(int)puVar3);
      *(undefined4 *)((int)this + 0x60c) = 0xfffffff8;
      *(undefined4 *)((int)this + 0x610) = 0;
      break;
    case 2:
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0047fcfd(puVar5,puVar3,0x900);
      *(undefined4 *)((int)this + 0x60c) = 0;
      *(undefined4 *)((int)this + 0x610) = 0xfffffff8;
      break;
    case 3:
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7b00,0,4);
      FUN_0047fcfd(puVar5,puVar3,0x900);
      *(undefined4 *)((int)this + 0x60c) = 8;
      *(undefined4 *)((int)this + 0x610) = 0;
    }
  }
  else {
    iVar6 = (-(uint)(*(int *)((int)this + 0x604) != 0) & 4) + 4;
    puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8400,0,4);
    FUN_0047fcfd(puVar5,puVar3,0x900);
    switch(uVar1) {
    case 0:
      *(undefined4 *)((int)this + 0x60c) = 0;
      *(int *)((int)this + 0x610) = iVar6;
      break;
    case 1:
      *(int *)((int)this + 0x60c) = -iVar6;
      *(undefined4 *)((int)this + 0x610) = 0;
      break;
    case 2:
      *(undefined4 *)((int)this + 0x60c) = 0;
      *(int *)((int)this + 0x610) = -iVar6;
      break;
    case 3:
      *(int *)((int)this + 0x60c) = iVar6;
      *(undefined4 *)((int)this + 0x610) = 0;
    }
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

