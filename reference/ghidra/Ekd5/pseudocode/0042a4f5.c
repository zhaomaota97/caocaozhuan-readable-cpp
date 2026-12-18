/* Ghidra pseudocode, not original source. Address: 0042a4f5 */

bool __thiscall FUN_0042a4f5(void *this,undefined2 param_1)

{
  uint uVar1;
  bool bVar2;
  ushort local_c [2];
  ushort local_8 [2];
  
  *(short *)((int)this + 0x1a) = *(short *)((int)this + 0x1a) + 1;
  if ((ushort)**(byte **)((int)this + 0x34) <= *(ushort *)((int)this + 0x1a)) {
    *(undefined2 *)((int)this + 0x1a) = 0;
  }
  *(ushort *)((int)this + 0x2a) =
       (ushort)*(byte *)(*(int *)((int)this + 0x34) + 1 + (uint)*(ushort *)((int)this + 0x1a));
  local_8[0] = *(ushort *)((int)this + 4);
  local_c[0] = *(ushort *)((int)this + 6);
  uVar1 = FUN_0042830a(local_8,local_c,*(short *)((int)this + 10),*(short *)((int)this + 0xc),
                       param_1);
  bVar2 = (uVar1 & 0xffff) != 0xffff;
  if (bVar2) {
    *(ushort *)((int)this + 4) = local_8[0];
    *(ushort *)((int)this + 6) = local_c[0];
    *(undefined2 *)((int)this + 0x2e) = param_1;
  }
  return bVar2;
}

