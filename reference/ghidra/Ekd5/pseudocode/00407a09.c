/* Ghidra pseudocode, not original source. Address: 00407a09 */

undefined4 __fastcall FUN_00407a09(void *param_1,undefined4 param_2,char param_3)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  
  bVar1 = 0;
  while( true ) {
    if (1 < bVar1) {
      uVar3 = FUN_004065f0(param_1,2);
      if (((uVar3 & 0xff) != 0xff) &&
         (cVar2 = FUN_00409540((int)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19)), cVar2 == param_3)) {
        return 1;
      }
      return 0;
    }
    uVar3 = FUN_004065f0(param_1,CONCAT31((int3)((uint)param_2 >> 8),bVar1));
    param_2 = extraout_EDX;
    if ((((uVar3 & 0xff) != 0xff) &&
        (iVar4 = FUN_0040c76e((uint)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19)),
        param_2 = extraout_EDX_00, iVar4 != 0)) &&
       (cVar2 = FUN_00409520((int)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19)),
       param_2 = extraout_EDX_01, cVar2 == param_3)) break;
    bVar1 = bVar1 + 1;
  }
  return 1;
}

