/* Ghidra pseudocode, not original source. Address: 004806e4 */

void FUN_004806e4(byte *param_1,int param_2,uint param_3)

{
  int iVar1;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  iVar1 = FUN_0047fc3c(param_3 >> 8);
  if (iVar1 == 0) {
    if ((0x1f < (param_3 & 0xff)) && ((param_3 & 0xff) < 0x80)) {
      iVar1 = (param_3 - 0x20) * 0x10;
      param_3 = 8;
      local_24 = *(undefined4 *)(&DAT_0048ecf8 + iVar1);
      uStack_20 = *(undefined4 *)(&DAT_0048ecfc + iVar1);
      uStack_1c = *(undefined4 *)(&DAT_0048ed00 + iVar1);
      uStack_18 = *(undefined4 *)(&DAT_0048ed04 + iVar1);
    }
  }
  else {
    FUN_0047e698(param_3,&local_24);
    FUN_00480788((byte *)&local_24,0);
    param_3 = 0x10;
  }
  FUN_0047d239(DAT_0048ecf0,DAT_0048ece8,DAT_0048ecec);
  FUN_004806bd(param_1,param_2,param_3,0x10,(byte *)&local_24);
  return;
}

