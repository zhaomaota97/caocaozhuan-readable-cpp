/* Ghidra pseudocode, not original source. Address: 00433404 */

bool FUN_00433404(void)

{
  uint uVar1;
  bool bVar2;
  
  FUN_0045965d((ushort *)&DAT_0048c9c4,0x9d);
  FUN_00457428(0,0x9d,0xff,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048c9dc,0);
  if (DAT_004b2c10 == '\0') {
    FUN_0045965d((ushort *)&DAT_0048ca10,0x9d);
    FUN_0045965d((ushort *)&DAT_0048ca48,0x9d);
  }
  else {
    FUN_0045965d((ushort *)&DAT_0048ca98,0x9d);
    FUN_0045965d((ushort *)&DAT_0048cac4,0x9d);
    FUN_0045965d((ushort *)&DAT_0048cafc,0x9d);
  }
  uVar1 = FUN_0042de12((ushort *)&DAT_0048cb50,0);
  bVar2 = (uVar1 & 0xff) != 0;
  if (bVar2) {
    FUN_0045965d((ushort *)&DAT_0048cb94,0);
    FUN_0045965d((ushort *)&DAT_0048cbe0,0x9d);
  }
  else {
    FUN_0045965d((ushort *)&DAT_0048cb70,0);
  }
  return !bVar2;
}

