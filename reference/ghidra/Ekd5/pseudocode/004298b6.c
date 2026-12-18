/* Ghidra pseudocode, not original source. Address: 004298b6 */

uint FUN_004298b6(void)

{
  undefined4 uVar1;
  uint uVar2;
  BOOL BVar3;
  undefined2 uVar4;
  
  uVar1 = FUN_0040b913();
  if ((char)uVar1 == '\x02') {
    FUN_00429ff6();
    uVar2 = FUN_00429908();
    uVar4 = 0;
    if ((uVar2 & 8) != 0) {
      BVar3 = ShowWindow(DAT_004b7508,0);
      uVar4 = (undefined2)((uint)BVar3 >> 0x10);
    }
    uVar2 = CONCAT22(uVar4,(short)uVar2);
  }
  else {
    uVar2 = CONCAT22((short)((uint)uVar1 >> 0x10),(undefined2)DAT_004abf9c);
  }
  return uVar2;
}

