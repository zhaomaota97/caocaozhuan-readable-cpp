/* Ghidra pseudocode, not original source. Address: 0041a3f9 */

int FUN_0041a3f9(void)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_0040b913();
  iVar2 = FUN_0041a347();
  if (iVar2 != 0) {
    FUN_004759bc(0);
    if (cVar1 == '\x02') {
      FUN_0041a0c0(&DAT_00496f38);
      FUN_0041e5c2();
      FUN_00419fe2(0x496f38);
    }
    else if (cVar1 == '\x03') {
      FUN_0040be20(&DAT_004b3d08,5);
    }
  }
  return iVar2;
}

