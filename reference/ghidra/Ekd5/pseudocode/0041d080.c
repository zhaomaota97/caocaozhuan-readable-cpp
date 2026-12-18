/* Ghidra pseudocode, not original source. Address: 0041d080 */

void __fastcall FUN_0041d080(byte *param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  int iVar5;
  uint uVar6;
  undefined4 extraout_ECX;
  byte local_18;
  byte local_10;
  char local_8;
  
  local_18 = 0;
  local_10 = 0;
  bVar1 = FUN_0041dd70(*(int *)(param_1 + 0x14));
  local_8 = -1;
  bVar2 = FUN_0045533d(&DAT_004b4250,param_1[2],param_1[0x18],'\x04',*param_1);
  param_1[3] = bVar2;
  if (param_1[3] != 0xff) {
    *(undefined **)(param_1 + 8) = &DAT_004b2c50 + (uint)param_1[3] * 0x24;
    iVar5 = FUN_0045f670(*(undefined4 **)(param_1 + 8));
    *(undefined **)(param_1 + 0x10) = &DAT_004a1b68 + iVar5 * 0x48;
    iVar5 = FUN_0041c4e9(CONCAT31((int3)((uint)param_1 >> 8),*param_1),
                         CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[3]),0);
    if (iVar5 != 0) {
      switch(param_1[1]) {
      case 0x46:
        local_18 = FUN_0041dd70(*(int *)(param_1 + 0x10));
        local_10 = FUN_0041de30(*(void **)(param_1 + 0x10),0);
        FUN_0041df90(*(int *)(param_1 + 8));
        local_8 = '\"';
        break;
      case 0x47:
        local_18 = FUN_0041ddf0(*(int *)(param_1 + 0x10));
        local_10 = FUN_0041deb0(*(void **)(param_1 + 0x10),0);
        FUN_0041dfd0(*(int *)(param_1 + 8));
        local_8 = '\"';
        break;
      case 0x48:
        local_18 = FUN_0041ddb0(*(int *)(param_1 + 0x10));
        local_10 = FUN_0041de70(*(void **)(param_1 + 0x10),0);
        FUN_0041dfb0(*(int *)(param_1 + 8));
        local_8 = '#';
        break;
      case 0x49:
        local_18 = FUN_0041df90(*(int *)(param_1 + 0x10));
        local_10 = FUN_0041df30(*(void **)(param_1 + 0x10),0);
        FUN_0041dff0(*(int *)(param_1 + 8));
        local_8 = '$';
        break;
      case 0x4a:
        local_18 = FUN_0041dfb0(*(int *)(param_1 + 0x10));
        local_10 = FUN_0041def0(*(void **)(param_1 + 0x10),0);
        FUN_0041e010(*(int *)(param_1 + 8));
        local_8 = '%';
      }
      uVar6 = FUN_0047fab5(local_18,bVar1 / 2,0xff);
      uVar3 = (undefined1)uVar6;
      uVar6 = FUN_0047fab5(local_10,bVar1 / 2,0x32);
      uVar4 = (undefined1)uVar6;
      FUN_0041c762(param_1,local_8);
      switch(param_1[1]) {
      case 0x46:
        FUN_0041dd90(*(void **)(param_1 + 0x10),uVar3);
        FUN_0041de50(*(void **)(param_1 + 0x10),uVar4);
        FUN_0043f98e(*(void **)(param_1 + 8),0,1);
        break;
      case 0x47:
        FUN_0041de10(*(void **)(param_1 + 0x10),uVar3);
        FUN_0041ded0(*(void **)(param_1 + 0x10),uVar4);
        FUN_0043f98e(*(void **)(param_1 + 8),2,1);
        break;
      case 0x48:
        FUN_0041ddd0(*(void **)(param_1 + 0x10),uVar3);
        FUN_0041de90(*(void **)(param_1 + 0x10),uVar4);
        FUN_0043f98e(*(void **)(param_1 + 8),1,1);
        break;
      case 0x49:
        FUN_0045b850(*(void **)(param_1 + 0x10),uVar3);
        FUN_0041df50(*(void **)(param_1 + 0x10),uVar4);
        FUN_0043f98e(*(void **)(param_1 + 8),3,1);
        break;
      case 0x4a:
        FUN_0045b870(*(void **)(param_1 + 0x10),uVar3);
        FUN_0041df10(*(void **)(param_1 + 0x10),uVar4);
        FUN_0043f98e(*(void **)(param_1 + 8),4,1);
      }
    }
  }
  return;
}

