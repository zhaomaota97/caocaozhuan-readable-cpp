/* Ghidra pseudocode, not original source. Address: 0043c42e */

uint __thiscall FUN_0043c42e(void *this,uint param_1)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined *puVar4;
  undefined4 extraout_EDX;
  undefined8 uVar5;
  uint local_20;
  uint local_1c;
  uint local_c;
  
  puVar4 = &DAT_004a1b68 + *(int *)this * 0x48;
  cVar1 = FUN_00409540((int)(&DAT_004a1140 + (param_1 & 0xff) * 0x19));
  bVar2 = FUN_0041dd70((int)(&DAT_004a1140 + (param_1 & 0xff) * 0x19));
  local_20 = (uint)bVar2;
  if (cVar1 == '?') {
    if (local_20 == 0xff) {
      iVar3 = FUN_0040721b(puVar4,extraout_EDX);
      local_c = iVar3 - *(int *)((int)this + 0x10);
    }
    else {
      uVar5 = FUN_0040721b(puVar4,extraout_EDX);
      local_1c = local_20;
      if ((uint)((int)uVar5 - *(int *)((int)this + 0x10)) < local_20) {
        iVar3 = FUN_0040721b(puVar4,(int)((ulonglong)uVar5 >> 0x20));
        local_1c = iVar3 - *(int *)((int)this + 0x10);
      }
      local_c = local_1c;
    }
  }
  else {
    local_c = local_20;
    if (cVar1 == '@') {
      if (local_20 == 0xff) {
        iVar3 = FUN_0040724a(puVar4,0x40);
        local_c = iVar3 - *(int *)((int)this + 0x14);
      }
      else {
        iVar3 = FUN_0040724a(puVar4,0x40);
        if ((uint)(iVar3 - *(int *)((int)this + 0x14)) < local_20) {
          iVar3 = FUN_0040724a(puVar4,this);
          local_20 = iVar3 - *(int *)((int)this + 0x14);
        }
        local_c = local_20;
      }
    }
  }
  return local_c;
}

