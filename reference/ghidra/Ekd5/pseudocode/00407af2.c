/* Ghidra pseudocode, not original source. Address: 00407af2 */

undefined1 __fastcall FUN_00407af2(void *param_1,undefined4 param_2,char param_3)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined1 local_c;
  
  local_c = 0;
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
    uVar3 = FUN_004065f0(param_1,CONCAT31((int3)((uint)param_2 >> 8),bVar1));
    param_2 = extraout_EDX;
    if ((uVar3 & 0xff) != 0xff) {
      iVar4 = FUN_0040c76e((uint)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19));
      param_2 = extraout_EDX_00;
      if (iVar4 != 0) {
        cVar2 = FUN_00409520((int)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19));
        param_2 = extraout_EDX_01;
        if (cVar2 == param_3) {
          local_c = FUN_0041ddb0((int)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19));
          param_2 = extraout_EDX_02;
        }
      }
    }
  }
  uVar3 = FUN_004065f0(param_1,2);
  if ((uVar3 & 0xff) != 0xff) {
    cVar2 = FUN_00409540((int)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19));
    if (cVar2 == param_3) {
      local_c = FUN_0041dd70((int)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19));
    }
  }
  return local_c;
}

