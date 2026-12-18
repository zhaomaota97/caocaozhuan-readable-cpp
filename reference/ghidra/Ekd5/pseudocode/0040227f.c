/* Ghidra pseudocode, not original source. Address: 0040227f */

void __thiscall FUN_0040227f(void *this,uint param_1,uint param_2)

{
  undefined1 *local_8;
  
  local_8 = (undefined1 *)0x0;
  if (*(byte *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 1) < 0x28) {
    local_8 = *(undefined1 **)
               ((int)this +
               (uint)*(byte *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 1) * 4 + 500);
  }
  if (*(int *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 4) == 0) {
    if ((*(char *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 2) == '\0') &&
       (local_8 == (undefined1 *)0x0)) {
      FUN_0041e5db();
      FUN_0047d1f1(0,0,0);
      FUN_0047e09b(*(byte **)((int)this + (param_2 & 0xff) * 8 + 0x6bc),
                   *(HGLOBAL *)((int)this + (param_2 & 0xff) * 8 + 0x6c0),*(uint *)((int)this + 8),
                   *(int *)((int)this + 0xc),*(byte **)((int)this + (param_2 & 0xff) * 4 + 0xc2c));
      FUN_0047d1f1(4,0,0);
      FUN_0047e09b(*(byte **)((int)this + (param_2 & 0xff) * 8 + 0x6bc),
                   *(HGLOBAL *)((int)this + (param_2 & 0xff) * 8 + 0x6c0),*(uint *)((int)this + 8),
                   *(int *)((int)this + 0xc),
                   *(byte **)((int)this +
                             (uint)**(byte **)((int)this + (param_1 & 0xff) * 4 + 0x14) * 4 + 0xb4))
      ;
      FUN_0041e5f6();
    }
    else {
      FUN_0043030e(*(byte **)((int)this + (param_2 & 0xff) * 8 + 0x6bc),
                   *(HGLOBAL *)((int)this + (param_2 & 0xff) * 8 + 0x6c0),*(uint *)((int)this + 8),
                   *(int *)((int)this + 0xc),
                   *(byte **)((int)this +
                             (uint)**(byte **)((int)this + (param_1 & 0xff) * 4 + 0x14) * 4 + 0xb4),
                   *(byte **)((int)this + (param_2 & 0xff) * 4 + 0xc2c),
                   *(byte **)((int)this + 0xfd0),4,
                   *(byte *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 2),0,local_8,
                   *(byte *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 3));
    }
  }
  else {
    FUN_00430369(*(byte **)((int)this + (param_2 & 0xff) * 8 + 0x6bc),
                 *(HGLOBAL *)((int)this + (param_2 & 0xff) * 8 + 0x6c0),*(uint *)((int)this + 8),
                 *(int *)((int)this + 0xc),
                 *(byte **)((int)this +
                           (uint)**(byte **)((int)this + (param_1 & 0xff) * 4 + 0x14) * 4 + 0xb4),
                 *(byte **)((int)this +
                           (uint)*(byte *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 2) *
                           4 + 0x154),*(byte **)((int)this + (param_2 & 0xff) * 4 + 0xc2c),
                 *(byte **)((int)this + 0xfd0),4,local_8,
                 *(byte *)(*(int *)((int)this + (param_1 & 0xff) * 4 + 0x14) + 3));
  }
  return;
}

