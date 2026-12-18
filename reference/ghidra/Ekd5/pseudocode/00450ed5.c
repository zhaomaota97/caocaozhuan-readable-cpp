/* Ghidra pseudocode, not original source. Address: 00450ed5 */

void __cdecl
FUN_00450ed5(int param_1,uint param_2,int param_3,void *param_4,uint param_5,uint param_6,
            char param_7)

{
  bool bVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  uint local_20;
  uint local_1c;
  
  uVar4 = param_3 * 8 + 0x40U >> 3;
  if ((param_7 == '\x03') || (param_7 == '\x04')) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  FUN_0041e5db();
  FUN_0041e6a3(param_2,uVar4,0x80,8,0,0x1f);
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,-(uint)bVar1 & 0x100,0,4);
  FUN_0047d38d(8,8,pbVar2);
  if (bVar1) {
    local_1c = param_6;
  }
  else {
    local_1c = param_5;
  }
  uVar3 = FUN_0045111c(param_4,local_1c,param_4,param_1,local_1c);
  if (uVar3 != 0) {
    FUN_0047dbc3(param_2,uVar4,(param_2 - 1) + uVar3,uVar4 + 7,2);
  }
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aeb50,(-(uint)(param_1 != 0) & 0xffffffc0) + 0x80,0,4);
  FUN_0047d38d(8,8,pbVar2);
  if (bVar1) {
    local_20 = param_5;
  }
  else {
    local_20 = param_6;
  }
  uVar3 = FUN_0045111c(param_1,param_4,param_4,param_1,local_20);
  if (uVar3 != 0) {
    FUN_0047dbc3(param_2,uVar4,(param_2 - 1) + uVar3,uVar4 + 7,2);
  }
  FUN_0041e5f6();
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,1);
  FUN_0040ecbc(&DAT_00492f38,0);
  FUN_0040ecf4(&DAT_00492f38,0x1f);
  FUN_0040ec84(&DAT_00492f38,0x12);
  if (param_1 == 0) {
    MoveToXY(&DAT_00492f38,(param_2 >> 3) + 3,param_3);
    FUN_0040721b(param_4,extraout_EDX);
    FUN_0040faa0();
  }
  else if (param_1 == 1) {
    MoveToXY(&DAT_00492f38,(param_2 >> 3) + 3,param_3);
    FUN_0040724a(param_4,extraout_EDX_00);
    FUN_0040faa0();
  }
  FUN_0040ed0a(&DAT_00492f38,0);
  return;
}

