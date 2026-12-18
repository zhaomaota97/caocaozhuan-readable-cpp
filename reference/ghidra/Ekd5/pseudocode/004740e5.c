/* Ghidra pseudocode, not original source. Address: 004740e5 */

void __thiscall FUN_004740e5(void *this,int param_1,int param_2,int param_3,char param_4)

{
  byte bVar1;
  byte bVar2;
  int local_18;
  
  bVar1 = *(byte *)((int)this + 1);
  FUN_0041e5db();
  for (bVar2 = 0; bVar2 < *(byte *)this; bVar2 = bVar2 + 1) {
    if (param_4 == '\0') {
      local_18 = (uint)bVar2 * param_3;
    }
    else {
      local_18 = 0;
    }
    FUN_0042fab0((void *)((int)this + (uint)bVar2 * 0x18 + 8),param_1,local_18 + param_2,bVar1 + 2,
                 0x14,*(int *)(*(int *)((int)this + 4) + (uint)bVar2 * 4),bVar2,
                 (-(*(char *)((int)this + bVar2 + 0x128) != '\x01') & 0xc0U) + 0x40);
    FUN_00473c61((uint *)((int)this + (uint)bVar2 * 0x18 + 8));
  }
  FUN_0041e5f6();
  return;
}

