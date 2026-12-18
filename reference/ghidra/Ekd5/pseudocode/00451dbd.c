/* Ghidra pseudocode, not original source. Address: 00451dbd */

void __thiscall FUN_00451dbd(void *this,byte *param_1,HGLOBAL param_2,char param_3)

{
  uint local_c;
  uint local_8;
  
  if (*(char *)((int)this + 0x6e) != param_3) {
    *(char *)((int)this + 0x6e) = param_3;
    _memset((void *)((int)this + 0x126f),0,0x900);
    for (local_8 = 0; local_8 < 0x30; local_8 = local_8 + 1) {
      for (local_c = 0; local_c < 0x30; local_c = local_c + 1) {
        if (local_8 % 2 == local_c % 2) {
          *(undefined1 *)((int)this + local_8 * 0x30 + local_c + 0x126f) =
               *(undefined1 *)((int)this + 0x6e);
        }
      }
    }
  }
  FUN_0047d1f1(4,0x1f,0);
  FUN_0047e09b(param_1,param_2,0x30,0x30,(byte *)((int)this + 0x126f));
  return;
}

