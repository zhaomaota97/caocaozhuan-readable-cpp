/* Ghidra pseudocode, not original source. Address: 0043c548 */

uint __thiscall FUN_0043c548(void *this,byte param_1,uint param_2,int param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  undefined *puVar6;
  undefined8 uVar7;
  uint local_8;
  
  puVar6 = &DAT_004a1b68 + *(int *)this * 0x48;
  local_8 = 0;
  switch(param_1) {
  case 0x26:
  case 0x42:
    iVar5 = FUN_0040721b(puVar6,param_1 - 0x26);
    local_8 = iVar5 - *(int *)((int)this + 0x10);
    break;
  case 0x27:
  case 0x29:
    uVar2 = FUN_0043f5e3((int *)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
    local_8 = uVar2 / 10 + 0x28;
    if (param_3 == 0) {
      uVar3 = FUN_0043f67f(this);
      uVar4 = FUN_0047fb13(200);
      if (uVar4 < uVar3) {
        local_8 = FUN_0047fb13(6);
        local_8 = uVar2 / 10 + 0x2d + local_8;
      }
    }
    break;
  case 0x28:
  case 0x2a:
  case 0x2b:
  case 0x43:
    uVar2 = FUN_0043f5e3((int *)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
    local_8 = (uVar2 >> 1) + 0x46;
    if (param_3 == 0) {
      uVar3 = FUN_0043f67f(this);
      uVar4 = FUN_0047fb13(200);
      if (uVar4 < uVar3) {
        local_8 = FUN_0047fb13(6);
        local_8 = (uVar2 >> 1) + 0x4b + local_8;
      }
    }
    break;
  case 0x2c:
  case 0x2d:
    bVar1 = FUN_00425ad0((int)(&DAT_004af4c0 + (uint)param_1 * 0x46));
    local_8 = (uint)bVar1;
  }
  uVar2 = (uint)param_1;
  if ((uVar2 == 0x2c) || (param_1 == 0x2d)) {
    iVar5 = *(int *)((int)this + 0x14);
    uVar7 = FUN_0040724a(puVar6,uVar2);
    if ((uint)uVar7 < local_8 + iVar5) {
      iVar5 = FUN_0040724a(puVar6,(int)((ulonglong)uVar7 >> 0x20));
      local_8 = iVar5 - *(int *)((int)this + 0x14);
    }
  }
  else {
    iVar5 = *(int *)((int)this + 0x10);
    uVar7 = FUN_0040721b(puVar6,uVar2);
    if ((uint)uVar7 < local_8 + iVar5) {
      iVar5 = FUN_0040721b(puVar6,(int)((ulonglong)uVar7 >> 0x20));
      local_8 = iVar5 - *(int *)((int)this + 0x10);
    }
  }
  return local_8;
}

