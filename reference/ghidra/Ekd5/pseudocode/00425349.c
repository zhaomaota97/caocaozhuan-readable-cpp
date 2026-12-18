/* Ghidra pseudocode, not original source. Address: 00425349 */

void __thiscall FUN_00425349(void *this,undefined1 param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  byte bVar2;
  byte bVar3;
  uint local_c;
  
  *(undefined1 *)((int)this + 0xd) = *(undefined1 *)((int)this + 0xc);
  FUN_0043652e(*(void **)((int)this + 8),
               CONCAT31((int3)((uint)this >> 8),*(undefined1 *)((int)this + 0xc)),
               *(undefined1 *)((int)this + 0x2ca),(byte *)((int)this + 0xe),param_1,0xff,0xff);
  bVar3 = 0;
  bVar2 = 0;
  while (*(char *)((int)this + bVar2 + 0xd) != -1) {
    bVar1 = FUN_0042097a(*(undefined1 *)this,(uint)*(byte *)((int)this + bVar2 + 0xd));
    if (CONCAT31(extraout_var,bVar1) != 0) {
      *(undefined1 *)((int)this + bVar3 + 0xd) = *(undefined1 *)((int)this + bVar2 + 0xd);
      bVar3 = bVar3 + 1;
    }
    bVar2 = bVar2 + 1;
  }
  while (local_c = (uint)bVar3, *(char *)((int)this + local_c + 0xd) != -1) {
    *(undefined1 *)((int)this + local_c + 0xd) = 0xff;
    bVar3 = bVar3 + 1;
  }
  return;
}

