/* Ghidra pseudocode, not original source. Address: 0042a054 */

void FUN_0042a054(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uVar9;
  uint uVar10;
  ushort uVar11;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 *local_c;
  undefined2 *local_8;
  
  DAT_0049efa8 = 0;
  if (DAT_004aab94 == '\x01') {
    FUN_00418e10(0x4b0770);
    FUN_00418e10(0x4b0770);
    local_8 = (undefined2 *)FUN_0047fa40(&DAT_004af490,0x2dc,0,4);
    local_c = (undefined2 *)FUN_00426aa8(0);
    for (uVar11 = 0; uVar11 < 0x80; uVar11 = uVar11 + 1) {
      FUN_0042a5c3(local_c,local_8);
      local_c = (undefined2 *)((int)local_c + 0x40);
      local_8 = local_8 + 0x12;
    }
    FUN_0047fa40(&DAT_004af490,0x2dc,0,4);
    local_c = (undefined2 *)FUN_00426aa8(0);
    for (uVar11 = 0; uVar11 < 0x80; uVar11 = uVar11 + 1) {
      uVar1 = FUN_00418e50((int)local_c);
      FUN_0042abf0((int)local_c);
      if ((uVar1 & 0x8000) != 0) {
        uVar1 = FUN_0042ac90((int)local_c);
        uVar10 = FUN_004268aa(CONCAT22(extraout_var,uVar1));
        if ((uVar10 & 0xffff) == 0x1000) {
          FUN_0042a990(local_c);
          uVar2 = FUN_0042aff0((int)local_c);
          uVar3 = FUN_0042af70((int)local_c);
          uVar4 = FUN_0042afd0((int)local_c);
          uVar5 = FUN_0042ad10((int)local_c);
          uVar6 = FUN_0042acf0((int)local_c);
          uVar7 = FUN_0042adf0((int)local_c);
          uVar8 = FUN_0042add0((int)local_c);
          uVar9 = FUN_0042aa20((int)local_c);
          uVar10 = FUN_00428eb0(uVar1,uVar9,uVar8,uVar7,uVar6,uVar5,uVar4,uVar3,uVar2);
          FUN_00426aa8(CONCAT22(extraout_var_00,(short)uVar10));
        }
      }
      local_c = local_c + 0x20;
    }
    FUN_0042739b(1);
    DAT_004aab94 = '\0';
    FUN_004281b3();
    FUN_0041e405();
    FUN_0047650f(&DAT_004a1128);
    FUN_00476612(&DAT_004b0758);
    FUN_0042f699(2);
    FUN_00419d22(&DAT_00496f38,0);
  }
  else {
    FUN_0042739b(0);
    FUN_004281b3();
  }
  return;
}

