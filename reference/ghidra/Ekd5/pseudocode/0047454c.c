/* Ghidra pseudocode, not original source. Address: 0047454c */

uint __fastcall FUN_0047454c(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = CDAudioGetPlayingPos
                    (*(undefined4 *)(param_1 + 4),param_1 + 0x1c,param_1 + 0x1d,param_1 + 0x1e,
                     param_1 + 0x1f);
  if (iVar1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = (uint)*(byte *)(param_1 + 0x1c);
  }
  return uVar2;
}

