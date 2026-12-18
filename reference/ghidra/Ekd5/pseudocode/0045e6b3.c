/* Ghidra pseudocode, not original source. Address: 0045e6b3 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * __cdecl FUN_0045e6b3(int *param_1,uint param_2,int param_3)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined *puVar4;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint uVar5;
  byte bVar6;
  undefined4 *local_34;
  uint local_1c;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004856f1;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar2 = FUN_00480ff0(0);
  puVar3 = (undefined4 *)FUN_00480fe0(0x214);
  local_8 = 0;
  if (puVar3 == (undefined4 *)0x0) {
    local_34 = (undefined4 *)0x0;
  }
  else {
    local_34 = FUN_0045be6d(puVar3);
  }
  local_8 = 0xffffffff;
  DAT_004b5e84 = local_34;
  FUN_00480ff0(uVar2);
  if (DAT_004b5e84 == (undefined4 *)0x0) {
    MessageBoxA(DAT_004b6a68,&DAT_0048e498,&DAT_0048e488,0x30);
    puVar4 = (undefined *)0x0;
  }
  else {
    for (local_1c = 0; local_1c < 0x1f; local_1c = local_1c + 1) {
      *(undefined4 *)(&DAT_004b5e08 + local_1c * 4) = 0;
    }
    FUN_0045c119(DAT_004b5e84,param_1,param_2,param_3);
    DialogBoxParamA(DAT_004b6a60,(LPCSTR)0xec,DAT_004b6a68,FUN_0045e87d,0);
    uVar5 = extraout_ECX;
    for (bVar6 = 0; bVar6 < 0xf; bVar6 = bVar6 + 1) {
      bVar1 = FUN_0045f790(DAT_004b5e84,CONCAT31((int3)(uVar5 >> 8),bVar6));
      if (bVar1 == 0xff) {
        *(undefined4 *)(&DAT_004b5e08 + (uint)bVar6 * 4) = 0;
        uVar5 = extraout_ECX_00;
      }
      else {
        uVar2 = FUN_0045f830(DAT_004b5e84,(uint)bVar1);
        uVar5 = (uint)bVar6;
        *(undefined4 *)(&DAT_004b5e08 + uVar5 * 4) = uVar2;
      }
    }
    _DAT_004b5e44 = 0;
    if (DAT_004b5e84 != (undefined4 *)0x0) {
      FUN_0045f680(DAT_004b5e84,1);
    }
    puVar4 = &DAT_004b5e08;
  }
  ExceptionList = local_10;
  return puVar4;
}

