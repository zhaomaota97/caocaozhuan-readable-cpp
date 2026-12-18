/* Ghidra pseudocode, not original source. Address: 004116ee */

undefined4 __cdecl FUN_004116ee(void *param_1)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined3 extraout_var;
  
  uVar3 = FUN_004183f7(param_1,0x48);
  if ((uVar3 & 0xffff) == 0x8000) {
    uVar4 = 5;
  }
  else {
    bVar1 = FUN_0040b922();
    if ((CONCAT31(extraout_var,bVar1) != 0) &&
       (bVar2 = FUN_0041c330(0x4b3d08), (uint)bVar2 == (uVar3 & 0xff))) {
      return 1;
    }
    uVar4 = 0;
  }
  return uVar4;
}

