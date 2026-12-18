/* Ghidra pseudocode, not original source. Address: 0044e0d9 */

void __fastcall FUN_0044e0d9(int param_1)

{
  bool bVar1;
  char cVar2;
  undefined3 extraout_var;
  undefined1 local_24 [4];
  undefined4 local_20;
  undefined1 local_18;
  uint local_14;
  undefined4 local_10;
  byte local_8;
  byte local_7;
  
  local_18 = 0xff;
  FUN_0045f710(local_24);
  local_10 = 1;
  local_20 = 0;
  if (*(char *)(param_1 + 1) != '\0') {
    return;
  }
  local_14 = 0;
  while ((local_14 < 0x23 && (*(char *)(param_1 + 1) == '\0'))) {
    bVar1 = FUN_00425af0(&DAT_004b2c50 + local_14 * 0x24,0x80);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      cVar2 = FUN_00425ad0((int)(&DAT_004b2c50 + local_14 * 0x24));
      if (cVar2 == '\a') {
        cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + local_14 * 0x24));
        if (cVar2 == '\x02') {
          local_10 = 0;
        }
      }
    }
    local_14 = local_14 + 1;
  }
  FUN_0044c38b((undefined2 *)&local_8,1);
  FUN_0045503f(&DAT_004b4250,local_8,local_7);
  *(undefined1 *)(param_1 + 5) = 0;
  FUN_004759bc(1);
  FUN_0042b81b(0);
                    /* WARNING: Could not recover jumptable at 0x0044e1cd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ASave();
  return;
}

