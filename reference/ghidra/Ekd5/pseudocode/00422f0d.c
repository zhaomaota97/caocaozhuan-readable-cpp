/* Ghidra pseudocode, not original source. Address: 00422f0d */

void __fastcall FUN_00422f0d(byte *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 uVar6;
  undefined4 extraout_EDX_02;
  undefined8 uVar7;
  int local_24;
  byte *local_20;
  byte *local_14;
  byte *local_10;
  uint local_c;
  int local_8;
  
  if (*(int *)(param_1 + 0x4ac) != 0) {
    bVar1 = FUN_00425ad0((int)(&DAT_004af4c0 + (uint)*param_1 * 0x46));
    local_c = (uint)bVar1;
    iVar2 = FUN_00407a09(*(void **)(param_1 + 4),extraout_EDX,'1');
    if (iVar2 != 0) {
      bVar1 = FUN_00407af2(*(void **)(param_1 + 4),extraout_EDX_00,'1');
      local_c = local_c / bVar1;
    }
    uVar5 = local_c;
    uVar3 = FUN_00472840(*(int *)(param_1 + 8));
    local_8 = FUN_0047fa9e(uVar3,uVar5);
    local_14 = (byte *)0x0;
    bVar1 = *param_1;
    uVar6 = CONCAT31((int3)((uint)extraout_EDX_01 >> 8),bVar1);
    if (bVar1 == 0x14) {
      iVar2 = FUN_0040721b(*(void **)(param_1 + 4),uVar6);
      iVar4 = FUN_00472c90(*(int *)(param_1 + 8));
      if (*(int *)(param_1 + 0x84) < iVar2 - iVar4) {
        local_20 = *(byte **)(param_1 + 0x84);
      }
      else {
        iVar2 = FUN_0040721b(*(void **)(param_1 + 4),param_1);
        iVar4 = FUN_00472c90(*(int *)(param_1 + 8));
        local_20 = (byte *)(iVar2 - iVar4);
      }
      local_14 = local_20;
      local_10 = (byte *)-local_c;
    }
    else if (bVar1 == 0x16) {
      uVar7 = FUN_0040724a(*(void **)(param_1 + 4),uVar6);
      if (*(int *)(param_1 + 0x84) < (int)uVar7 - local_8) {
        local_24 = *(int *)(param_1 + 0x84);
      }
      else {
        local_24 = FUN_0040724a(*(void **)(param_1 + 4),(int)((ulonglong)uVar7 >> 0x20));
        local_24 = local_24 - local_8;
      }
      local_8 = local_8 + local_24;
      local_20 = (byte *)(local_24 - local_c);
      local_10 = local_20;
    }
    else {
      local_20 = param_1;
      local_10 = (byte *)-local_c;
    }
    FUN_00454f10(&DAT_004b4250,CONCAT31((int3)((uint)local_20 >> 8),param_1[1]),1);
    FUN_00450984(param_1[1],param_1[0xc],-(int)local_14,-(int)local_10,*(uint *)(param_1 + 0x2d0),
                 *(uint *)(param_1 + 0x2d4),0,1);
    iVar2 = FUN_00472c90(*(int *)(param_1 + 8));
    FUN_0043f6cd(*(int **)(param_1 + 8),extraout_EDX_02,(uint)(local_14 + iVar2));
    FUN_0043f70e(*(int **)(param_1 + 8),local_8,local_8);
    iVar2 = 1;
    bVar1 = FUN_00406650(*(int *)(param_1 + 4));
    FUN_00408950(*(void **)(param_1 + 4),(uint)bVar1 + *(int *)(param_1 + 0x2d0),iVar2);
    FUN_004082d6(*(void **)(param_1 + 4),0,*(int *)(param_1 + 0x2d4));
    uVar5 = FUN_0045f670(*(undefined4 **)(param_1 + 8));
    FUN_00479a01(uVar5);
  }
  return;
}

