/* Ghidra pseudocode, not original source. Address: 0043a956 */

void __fastcall FUN_0043a956(void *param_1)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  undefined3 extraout_var;
  undefined1 *puVar4;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined4 extraout_ECX;
  uint local_18;
  char *local_14;
  int local_10;
  byte local_c;
  uint local_8;
  
  FUN_0045f710(&local_18);
  local_8 = local_8 & 0xffffff00;
  cVar1 = FUN_00418c90((int)param_1);
  if ((((cVar1 == '\x02') && (DAT_004b2c20 != -1)) &&
      (iVar3 = FUN_0043b420(&DAT_004b2c20,(char *)((int)param_1 + 6)), iVar3 == 0)) &&
     (local_14 = FUN_00437e2e(param_1,(byte *)((int)param_1 + 6),&DAT_004b2c20,0xff,'\0'),
     *local_14 != -1)) {
    bVar2 = FUN_00425af0(param_1,0x80);
    if (CONCAT31(extraout_var,bVar2) == 0) {
      FUN_00441488(param_1,'\0',0xff,0xff);
    }
    else {
      FUN_0045503f(&DAT_004b4250,*(byte *)((int)param_1 + 6),*(byte *)((int)param_1 + 7));
    }
    FUN_00442ae4((int)param_1);
    local_10 = 0;
    while (iVar3 = FUN_0043b420(&DAT_004b2c20,(char *)((int)param_1 + 6)), iVar3 == 0) {
      local_c = local_14[local_10];
      puVar4 = FUN_004359f5((undefined1 *)((int)param_1 + 6),
                            CONCAT31((int3)((uint)extraout_ECX >> 8),local_c));
      FUN_004065a0(&local_18,puVar4);
      if ((local_18 & 0xff) != 0xff) {
        FUN_0044201b(param_1,local_c);
        FUN_004065a0((void *)((int)param_1 + 6),(undefined1 *)&local_18);
        bVar2 = FUN_00425af0(param_1,0x80);
        if ((CONCAT31(extraout_var_00,bVar2) == 0) && (99 < (local_8 & 0xff))) {
          local_8 = CONCAT31(local_8._1_3_,(char)local_8 + '\x01');
        }
      }
      local_10 = local_10 + 1;
    }
    bVar2 = FUN_00425af0(param_1,0x80);
    if (CONCAT31(extraout_var_01,bVar2) == 0) {
      FUN_00442718(param_1,4);
    }
    FUN_00442abb((int)param_1);
    FUN_0044a88a(0x4b3d08);
  }
  return;
}

