/* Ghidra pseudocode, not original source. Address: 00401000 */

undefined4 __thiscall FUN_00401000(void *this,undefined4 *param_1)

{
  undefined4 uVar1;
  int iVar2;
  byte bVar3;
  
  if (*(int *)((int)this + 0x294) == 0) {
    FUN_004807f0(this,param_1,0x14);
    *(undefined4 *)((int)this + 0x294) = 0x14;
    for (bVar3 = 0; param_1 = param_1 + 5, bVar3 < *(byte *)this; bVar3 = bVar3 + 1) {
      *(undefined4 **)((int)this + (uint)bVar3 * 4 + 0x14) = param_1;
    }
    *(uint *)((int)this + 0x294) = *(int *)((int)this + 0x294) + (uint)bVar3 * 0x14;
    iVar2 = *(int *)((int)this + 8) * *(int *)((int)this + 0xc);
    for (bVar3 = 0; bVar3 < *(byte *)((int)this + 1); bVar3 = bVar3 + 1) {
      *(undefined4 **)((int)this + (uint)bVar3 * 4 + 0xb4) = param_1;
      param_1 = (undefined4 *)((int)param_1 + iVar2);
    }
    *(uint *)((int)this + 0x294) = *(int *)((int)this + 0x294) + (uint)bVar3 * iVar2;
    for (bVar3 = 0; bVar3 < *(byte *)((int)this + 2); bVar3 = bVar3 + 1) {
      *(undefined4 **)((int)this + (uint)bVar3 * 4 + 0x154) = param_1;
      param_1 = (undefined4 *)((int)param_1 + iVar2);
    }
    *(uint *)((int)this + 0x294) = *(int *)((int)this + 0x294) + (uint)bVar3 * iVar2;
    for (bVar3 = 0; bVar3 < *(byte *)((int)this + 3); bVar3 = bVar3 + 1) {
      *(undefined4 **)((int)this + (uint)bVar3 * 4 + 500) = param_1;
      param_1 = param_1 + 0xc0;
    }
    *(uint *)((int)this + 0x294) = *(int *)((int)this + 0x294) + (uint)bVar3 * 0x300;
    uVar1 = *(undefined4 *)((int)this + 0x294);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

