/* Ghidra pseudocode, not original source. Address: 0043f84d */

uint __fastcall FUN_0043f84d(int *param_1)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  uint local_8;
  
  bVar1 = FUN_0043b470(param_1);
  if (bVar1 < 0x1b) {
    pbVar2 = (byte *)FUN_00403360((int)param_1);
    bVar1 = FUN_00435991(pbVar2);
    uVar3 = (uint)bVar1;
    bVar1 = FUN_0043b470(param_1);
    local_8 = FUN_00443090(&DAT_004ae4e0 + (uint)bVar1 * 0x3c,uVar3);
    local_8 = local_8 & 0xff;
    if (local_8 == 0xff) {
      local_8 = 0;
    }
  }
  else {
    local_8 = 0;
  }
  return local_8;
}

