/* Ghidra pseudocode, not original source. Address: 0041cf61 */

void __fastcall FUN_0041cf61(byte *param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 extraout_ECX;
  
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[2],param_1[0x18],'\x04',*param_1);
  param_1[3] = bVar1;
  if (param_1[3] != 0xff) {
    *(undefined **)(param_1 + 8) = &DAT_004b2c50 + (uint)param_1[3] * 0x24;
    iVar2 = FUN_0045f670(*(undefined4 **)(param_1 + 8));
    *(undefined **)(param_1 + 0x10) = &DAT_004a1b68 + iVar2 * 0x48;
    iVar2 = FUN_0041c4e9(CONCAT31((int3)((uint)param_1 >> 8),*param_1),
                         CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[3]),0);
    if (iVar2 != 0) {
      FUN_0041c762(param_1,',');
      switch(param_1[1]) {
      case 0x41:
        FUN_00418da0(*(void **)(param_1 + 8),8);
        break;
      case 0x42:
        FUN_00418da0(*(void **)(param_1 + 8),0x10);
        break;
      case 0x43:
        FUN_00418da0(*(void **)(param_1 + 8),2);
        break;
      case 0x44:
        FUN_00418da0(*(void **)(param_1 + 8),4);
        break;
      case 0x45:
        FUN_00418da0(*(void **)(param_1 + 8),0x1e);
      }
    }
  }
  return;
}

