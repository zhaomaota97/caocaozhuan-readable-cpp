/* Ghidra pseudocode, not original source. Address: 00405e03 */

void __fastcall FUN_00405e03(void *param_1)

{
  bool bVar1;
  int iVar2;
  undefined *puVar3;
  uint uVar4;
  undefined3 extraout_var;
  uint extraout_ECX;
  byte bVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar6;
  undefined4 extraout_EDX_01;
  uint extraout_EDX_02;
  uint local_20;
  uint local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  FUN_0047fd13((undefined4 *)((int)param_1 + 0x84),0x74,0);
  FUN_0047fd13((undefined4 *)((int)param_1 + 0x254),0x74,0);
  bVar5 = 0;
  do {
    if (*(char *)((int)param_1 + bVar5 + 0x10) == -1) {
      return;
    }
    *(undefined1 *)((int)param_1 + 1) = *(undefined1 *)((int)param_1 + bVar5 + 0x10);
    iVar2 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)param_1 + 1) * 0x24));
    puVar3 = &DAT_004a1b68 + iVar2 * 0x48;
    uVar4 = FUN_0043bc4b(*(void **)((int)param_1 + 0xc),(int)puVar3,1,(uint)(DAT_00492e04 != 0));
    *(uint *)((int)param_1 + (uint)bVar5 * 4 + 0x84) = uVar4;
    if (bVar5 == 0) {
      iVar2 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*(byte *)((int)param_1 + 1) * 0x24));
      if (iVar2 != 0) {
        uVar4 = FUN_00405d69((int)param_1);
        bVar1 = FUN_0047fb32(uVar4 & 0xff);
        if (CONCAT31(extraout_var,bVar1) != 0) {
          iVar2 = FUN_00407a09(puVar3,extraout_EDX,'9');
          if (iVar2 == 0) {
            *(int *)((int)param_1 + 0x84) = (*(int *)((int)param_1 + 0x84) * 3) / 2;
          }
          else {
            *(undefined4 *)((int)param_1 + 0x84) = 0;
          }
          *(undefined4 *)((int)param_1 + 0x604) = 1;
        }
      }
    }
    uVar6 = 0;
    if (*(byte *)((int)param_1 + 0x608) != 0) {
      iVar2 = FUN_00407a09(puVar3,(uint)*(byte *)((int)param_1 + 0x608),':');
      uVar6 = extraout_EDX_00;
      if (iVar2 != 0) {
        *(undefined4 *)((int)param_1 + (uint)bVar5 * 4 + 0x84) = 0;
      }
    }
    iVar2 = FUN_00407a09(puVar3,uVar6,'<');
    if (iVar2 == 0) {
LAB_00406065:
      uVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*(byte *)((int)param_1 + 1) * 0x24));
      if (uVar4 < *(uint *)((int)param_1 + (uint)bVar5 * 4 + 0x84)) {
        local_18 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*(byte *)((int)param_1 + 1) * 0x24));
      }
      else {
        local_18 = *(undefined4 *)((int)param_1 + (uint)bVar5 * 4 + 0x84);
      }
      *(undefined4 *)((int)param_1 + (uint)bVar5 * 4 + 0x84) = local_18;
    }
    else {
      iVar2 = FUN_00472840((int)(&DAT_004b2c50 + (uint)*(byte *)((int)param_1 + 1) * 0x24));
      if (iVar2 == 0) goto LAB_00406065;
      uVar4 = FUN_00472840((int)(&DAT_004b2c50 + (uint)*(byte *)((int)param_1 + 1) * 0x24));
      if (uVar4 < *(uint *)((int)param_1 + (uint)bVar5 * 4 + 0x84)) {
        local_14 = FUN_00472840((int)(&DAT_004b2c50 + (uint)*(byte *)((int)param_1 + 1) * 0x24));
      }
      else {
        local_14 = *(undefined4 *)((int)param_1 + (uint)bVar5 * 4 + 0x84);
      }
      *(undefined4 *)((int)param_1 + (uint)bVar5 * 4 + 0x254) = local_14;
      *(undefined4 *)((int)param_1 + (uint)bVar5 * 4 + 0x84) = 0;
    }
    uVar4 = FUN_0040379b(param_1,(uint)bVar5);
    if (*(uint *)((int)param_1 + 0x428) < uVar4) {
      local_1c = FUN_0040379b(param_1,CONCAT31((int3)((uint)extraout_EDX_01 >> 8),bVar5));
      uVar4 = extraout_ECX;
    }
    else {
      uVar4 = *(uint *)((int)param_1 + 0x428);
      local_1c = uVar4;
    }
    *(uint *)((int)param_1 + 0x428) = local_1c;
    uVar4 = FUN_0040397d(param_1,CONCAT31((int3)(uVar4 >> 8),bVar5));
    if (*(uint *)((int)param_1 + 0x42c) < uVar4) {
      local_20 = FUN_0040397d(param_1,CONCAT31((int3)(uVar4 >> 8),bVar5));
      uVar4 = extraout_EDX_02;
    }
    else {
      uVar4 = *(uint *)((int)param_1 + 0x42c);
      local_20 = uVar4;
    }
    *(uint *)((int)param_1 + 0x42c) = local_20;
    uVar4 = FUN_00403a85(param_1,CONCAT31((int3)(uVar4 >> 8),bVar5));
    *(uint *)((int)param_1 + (uint)bVar5 * 4 + 0x430) = uVar4;
    bVar5 = bVar5 + 1;
  } while( true );
}

