/* Ghidra pseudocode, not original source. Address: 00429908 */

uint FUN_00429908(void)

{
  byte bVar1;
  uint uVar2;
  
  FUN_00426ba3();
  do {
    bVar1 = FUN_0041c310(0x4b0770);
    FUN_00403340(&DAT_004b1b18,(uint)bVar1);
    DAT_004abf9c = 0;
    FUN_00425bc2(&DAT_00497fb0);
    DAT_004af4bc = FUN_0042c56b();
    FUN_00429d71();
    FUN_00429f30();
    uVar2 = FUN_004299bd();
    if ((DAT_004abf9c & 0x6e) != 0) break;
    FUN_00429c95();
    FUN_00427f8e();
    FUN_0041e5db();
    FUN_00427ff2();
    FUN_0041e5f6();
    FUN_00429733(0);
    FUN_0042c4e0();
    uVar2 = DAT_004abf9c & 0x6e;
  } while (uVar2 == 0);
  uVar2 = CONCAT22((short)(uVar2 >> 0x10),(undefined2)DAT_004abf9c);
  return uVar2;
}

