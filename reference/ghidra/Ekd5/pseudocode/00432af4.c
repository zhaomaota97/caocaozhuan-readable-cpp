/* Ghidra pseudocode, not original source. Address: 00432af4 */

void __thiscall FUN_00432af4(void *this,int param_1,void *param_2,int param_3)

{
  byte bVar1;
  void *pvVar2;
  int iVar3;
  void *pvVar4;
  int iVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_c;
  int local_8;
  
  local_c = 0;
  local_8 = 0;
  bVar1 = FUN_00432aa1(this,param_1);
  if (bVar1 != 0xff) {
    pvVar2 = (void *)((int)this + (uint)bVar1 * 0xc);
    iVar5 = param_3 + 0x28;
    iVar3 = *(int *)((int)pvVar2 + 4) - (int)param_2;
    if ((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2 < 0) {
      iVar3 = *(int *)((int)pvVar2 + 4) - (int)param_2;
      local_20 = -((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2);
    }
    else {
      iVar3 = *(int *)((int)pvVar2 + 4) - (int)param_2;
      local_20 = (int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2;
    }
    iVar3 = *(int *)((int)pvVar2 + 8) - iVar5;
    if ((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2 < 0) {
      iVar3 = *(int *)((int)pvVar2 + 8) - iVar5;
      local_24 = -((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2);
    }
    else {
      iVar3 = *(int *)((int)pvVar2 + 8) - iVar5;
      local_24 = (int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2;
    }
    if (local_24 < local_20) {
      iVar3 = *(int *)((int)pvVar2 + 4) - (int)param_2;
      if ((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2 < 0) {
        iVar3 = *(int *)((int)pvVar2 + 4) - (int)param_2;
        local_28 = -((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2);
      }
      else {
        iVar3 = *(int *)((int)pvVar2 + 4) - (int)param_2;
        local_28 = (int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2;
      }
      local_2c = local_28;
    }
    else {
      iVar3 = *(int *)((int)pvVar2 + 8) - iVar5;
      if ((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2 < 0) {
        iVar3 = *(int *)((int)pvVar2 + 8) - iVar5;
        local_30 = -((int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2);
      }
      else {
        iVar3 = *(int *)((int)pvVar2 + 8) - iVar5;
        local_30 = (int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2;
      }
      local_2c = local_30;
    }
    if (local_2c != 0) {
      local_c = ((int)param_2 - *(int *)((int)pvVar2 + 4)) / local_2c;
      local_8 = (iVar5 - *(int *)((int)pvVar2 + 8)) / local_2c;
    }
    if (local_c == 0) {
      local_c = ((-1 < *(int *)((int)pvVar2 + 4) - (int)param_2) - 1 & 2) - 1;
    }
    if (local_8 == 0) {
      local_8 = ((-1 < *(int *)((int)pvVar2 + 8) - iVar5) - 1 & 2) - 1;
    }
    while( true ) {
      if (*(int *)((int)pvVar2 + 4) - (int)param_2 < 0) {
        local_34 = -(*(int *)((int)pvVar2 + 4) - (int)param_2);
      }
      else {
        local_34 = *(int *)((int)pvVar2 + 4) - (int)param_2;
      }
      if (local_c < 0) {
        local_38 = -local_c;
      }
      else {
        local_38 = local_c;
      }
      if (local_34 < local_38) {
        local_c = (int)param_2 - *(int *)((int)pvVar2 + 4);
      }
      if (*(int *)((int)pvVar2 + 8) - iVar5 < 0) {
        local_3c = -(*(int *)((int)pvVar2 + 8) - iVar5);
      }
      else {
        local_3c = *(int *)((int)pvVar2 + 8) - iVar5;
      }
      if (local_8 < 0) {
        local_40 = -local_8;
      }
      else {
        local_40 = local_8;
      }
      if (local_3c < local_40) {
        local_8 = iVar5 - *(int *)((int)pvVar2 + 8);
      }
      FUN_0041e5db();
      FUN_00432e21(this,CONCAT31((int3)((uint)extraout_ECX >> 8),bVar1));
      pvVar4 = *(void **)((int)pvVar2 + 4);
      if (*(void **)((int)pvVar2 + 4) != param_2) {
        *(int *)((int)pvVar2 + 4) = *(int *)((int)pvVar2 + 4) + local_c;
        pvVar4 = pvVar2;
      }
      if (*(int *)((int)pvVar2 + 8) != iVar5) {
        *(int *)((int)pvVar2 + 8) = *(int *)((int)pvVar2 + 8) + local_8;
        pvVar4 = pvVar2;
      }
      FUN_00432e7d(this,CONCAT31((int3)((uint)pvVar4 >> 8),bVar1));
      FUN_00432ed9(this,extraout_EDX,bVar1,0,1);
      FUN_0041e5f6();
      if ((*(void **)((int)pvVar2 + 4) == param_2) && (*(int *)((int)pvVar2 + 8) == iVar5)) break;
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
    }
  }
  return;
}

