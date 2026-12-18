/* Ghidra pseudocode, not original source. Address: 00427040 */

undefined4 FUN_00427040(void)

{
  byte bVar1;
  uint in_EAX;
  uint uVar2;
  ushort uVar3;
  ushort local_10;
  
  local_10 = 0;
  uVar2 = in_EAX & 0xffff0000;
  bVar1 = 0;
  for (uVar3 = 0; uVar3 < 0xf; uVar3 = uVar3 + 1) {
    if (((&DAT_0049efb0)[uVar3] != -1) && (bVar1 < (byte)(&DAT_00498060)[uVar3])) {
      bVar1 = (&DAT_00498060)[uVar3];
      local_10 = uVar3;
    }
    uVar2 = 0;
  }
  return CONCAT22((short)(uVar2 >> 0x10),local_10);
}

