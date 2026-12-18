/* Ghidra pseudocode, not original source. Address: 00461157 */

void __fastcall FUN_00461157(int *param_1)

{
  byte *pbVar1;
  int iVar2;
  
  if (*param_1 != 0) {
    FUN_0045461c(&DAT_004b4250);
    CPane::SetBorders((CPane *)&DAT_004b3d08,(tagRECT *)(param_1 + 0xe));
    pbVar1 = (byte *)FUN_00461c70(0x4b3d08);
    FUN_00455db9(&DAT_004b4250,(int)((param_1[0xe] - (uint)*pbVar1) * 0x30) / 6);
    iVar2 = FUN_00461c70(0x4b3d08);
    FUN_00455de0(&DAT_004b4250,(int)((param_1[0xf] - (uint)*(byte *)(iVar2 + 1)) * 0x30) / 6);
    FUN_00460d59(param_1);
    ReleaseCapture();
  }
  FUN_0047cae3(0);
  return;
}

