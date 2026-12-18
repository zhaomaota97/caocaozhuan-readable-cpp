/* Ghidra pseudocode, not original source. Address: 0045b5fe */

void FUN_0045b5fe(uint param_1)

{
  char cVar1;
  undefined1 *puVar2;
  uint local_18;
  undefined4 local_14;
  uint local_10;
  uint local_c;
  undefined4 local_8;
  
  FUN_0045f710(&local_18);
  cVar1 = FUN_0044f9a0(0x4b3d08);
  if ((cVar1 == '\0') &&
     (cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24)), cVar1 == '\x02')) {
    local_14 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
    local_8 = local_14;
    puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
    FUN_004065a0(&local_18,puVar2);
    local_10 = local_18 & 0xff;
    local_c = local_18 >> 8 & 0xff;
    FUN_0045b910(&DAT_00492f90);
    FUN_0044c601();
  }
  return;
}

