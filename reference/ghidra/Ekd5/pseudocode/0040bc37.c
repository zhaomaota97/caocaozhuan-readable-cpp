/* Ghidra pseudocode, not original source. Address: 0040bc37 */

void FUN_0040bc37(void)

{
  byte bVar1;
  char cVar2;
  undefined2 extraout_var;
  byte *local_8;
  
  bVar1 = FUN_0044f9a0(0x4ac63c);
  cVar2 = FUN_0040b8b0(&DAT_004ac63c);
  FUN_0042b81b(0xe);
  if (cVar2 == '\0') {
    local_8 = (byte *)FUN_0047fa40(&DAT_004aab80,0x3e800,0,4);
    if (DAT_0048bae4 != bVar1) {
      FUN_0040bc1a((uint)bVar1,local_8);
      DAT_0048bae4 = (uint)bVar1;
    }
  }
  else if (cVar2 == '\x01') {
    local_8 = (byte *)FUN_0047fa40(&DAT_004aab80,0x7d000,0,4);
    bVar1 = bVar1 + 0x72;
    if (DAT_0048bae8 != bVar1) {
      DAT_0048bae8 = (uint)bVar1;
      FUN_0040bc1a((uint)bVar1,local_8);
    }
  }
  else if (cVar2 == '\x02') {
    local_8 = (byte *)FUN_0047fa40(&DAT_004aab80,0,0,4);
    bVar1 = bVar1 + 0x28;
    if (DAT_0048bae0 != bVar1) {
      DAT_0048bae0 = (uint)bVar1;
      FUN_0040bc1a((uint)bVar1,local_8);
    }
  }
  FUN_0047cae3(0);
  FUN_0047b4f7();
  FUN_0041e5db();
  FUN_0041e68f();
  FUN_0041e050(CONCAT22(extraout_var,(ushort)bVar1),'\0');
  FUN_0047d1ca(7);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x28,0x280,400,local_8);
  FUN_0041e5f6();
  FUN_0042b81b(0);
  return;
}

