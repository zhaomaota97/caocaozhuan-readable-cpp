/* Ghidra pseudocode, not original source. Address: 0047980d */

int __cdecl FUN_0047980d(int param_1)

{
  char cVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined4 uVar3;
  int iVar4;
  int local_14;
  int local_10;
  int local_8;
  
  local_8 = 0;
  _memset(&DAT_004b6cf0,0xffff,0x800);
  for (local_10 = 0; local_10 < 0x73; local_10 = local_10 + 1) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + local_10 * 0x24));
    if (((cVar1 == '\x02') &&
        ((param_1 == 0 ||
         (bVar2 = FUN_00406710((int)(&DAT_004b2c50 + local_10 * 0x24)),
         CONCAT31(extraout_var,bVar2) != 0)))) &&
       ((param_1 != 0 ||
        (bVar2 = FUN_00406710((int)(&DAT_004b2c50 + local_10 * 0x24)),
        CONCAT31(extraout_var_00,bVar2) == 0)))) {
      uVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + local_10 * 0x24));
      *(undefined4 *)(&DAT_004b6cf0 + local_8 * 4) = uVar3;
      iVar4 = local_8 + 1;
      for (local_14 = local_8;
          (local_8 = iVar4, 0 < local_14 &&
          (*(uint *)(&DAT_004b6cf0 + local_14 * 4) < *(uint *)(&DAT_004b6cec + local_14 * 4)));
          local_14 = local_14 + -1) {
        uVar3 = *(undefined4 *)(&DAT_004b6cec + local_14 * 4);
        *(undefined4 *)(&DAT_004b6cec + local_14 * 4) =
             *(undefined4 *)(&DAT_004b6cf0 + local_14 * 4);
        *(undefined4 *)(&DAT_004b6cf0 + local_14 * 4) = uVar3;
      }
    }
  }
  return local_8;
}

