/* Ghidra pseudocode, not original source. Address: 004019a4 */

byte __thiscall FUN_004019a4(void *this,byte param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  uint uVar5;
  
  if (0x74 < (uint)*(byte *)((int)this + 0x2a4) + (uint)param_1) {
    param_1 = 0x74 - *(char *)((int)this + 0x2a4);
  }
  uVar5 = *(int *)((int)this + 8) * *(int *)((int)this + 0xc);
  iVar1 = *(int *)((int)this + 8) / 2;
  iVar2 = *(int *)((int)this + 0xc) / 2;
  bVar4 = 0;
  while ((bVar4 < param_1 &&
         ((int)(*(int *)((int)this + 0x2a0) + uVar5) < *(int *)((int)this + 0x29c)))) {
    *(int *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 0x31c) =
         *(int *)(param_2 + (uint)bVar4 * 8) - iVar1;
    *(int *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 800) =
         *(int *)(param_2 + 4 + (uint)bVar4 * 8) - iVar2;
    *(undefined4 *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 0x6c0) =
         0xfffffc18;
    *(undefined4 *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 0x6bc) =
         0xfffffc18;
    *(int *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 4 + 0xc2c) =
         *(int *)((int)this + 0x298) + *(int *)((int)this + 0x2a0);
    bVar4 = bVar4 + 1;
    *(uint *)((int)this + 0x2a0) = *(int *)((int)this + 0x2a0) + uVar5;
  }
  for (; bVar4 < param_1; bVar4 = bVar4 + 1) {
    uVar3 = FUN_00401386(this,uVar5);
    *(undefined4 *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 4 + 0xc2c) =
         uVar3;
    if (*(int *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 4 + 0xc2c) == 0)
    break;
    *(int *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 0x31c) =
         *(int *)(param_2 + (uint)bVar4 * 8) - iVar1;
    *(int *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 800) =
         *(int *)(param_2 + 4 + (uint)bVar4 * 8) - iVar2;
    *(undefined4 *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 0x6c0) =
         0xfffffc18;
    *(undefined4 *)((int)this + ((uint)*(byte *)((int)this + 0x2a4) + (uint)bVar4) * 8 + 0x6bc) =
         0xfffffc18;
  }
  *(byte *)((int)this + 0x2a4) = *(char *)((int)this + 0x2a4) + bVar4;
  return bVar4;
}

