/* Ghidra pseudocode, not original source. Address: 00459487 */

undefined4 FUN_00459487(int param_1,byte param_2,byte param_3,uint param_4)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined2 *puVar6;
  undefined2 extraout_var;
  byte bVar7;
  undefined2 local_20 [2];
  byte local_1c;
  byte local_18 [4];
  undefined2 local_14;
  undefined1 local_10;
  undefined3 uStack_f;
  byte local_c;
  byte local_b;
  uint *local_8;
  
  FUN_0045f710(&local_c);
  local_8 = (uint *)FUN_00456079(param_1);
  if (local_8 == (uint *)0xffffffff) {
    uVar4 = 0xffffffff;
  }
  else {
    cVar1 = FUN_00418c90((int)local_8);
    if (cVar1 == '\x03') {
      FUN_0044268c(local_8,param_2,param_3);
      FUN_00442b03(local_8,param_2,param_3,0,0);
      uVar4 = 0xffffffff;
    }
    else if ((param_2 < DAT_004b422c) && (param_3 < DAT_004b422d)) {
      local_1c = FUN_00425ad0((int)local_8);
      uVar2 = FUN_00425b50((int)local_8);
      _local_10 = CONCAT31(uStack_f,uVar2);
      FUN_0043b490(local_8,(undefined2 *)local_18);
      FUN_0045f710(&local_14);
      FUN_00406690(local_8,6);
      FUN_00442718(local_8,0x80);
      FUN_00442669(local_8,0);
      local_14 = CONCAT11(param_3,param_2);
      bVar3 = FUN_00435884((byte *)&local_14);
      if (bVar3 != 0xff) {
        uVar5 = FUN_0043b470((int *)local_8);
        puVar6 = FUN_0043f040(local_20,CONCAT22(extraout_var,local_14),uVar5);
        FUN_004065a0(&local_c,(undefined1 *)puVar6);
        param_2 = local_c;
        param_3 = local_b;
      }
      FUN_0044268c(local_8,param_2,param_3);
      FUN_0043ad1c(local_8);
      FUN_00442669(local_8,local_1c);
      FUN_00406690(local_8,0x80);
      FUN_00442718(local_8,(byte)_local_10 & 0xf7);
      FUN_0045b6d0(local_8,local_18);
      if ((param_4 != 0xffff) && (param_4 < 4)) {
        FUN_00406670(local_8,(undefined1)param_4);
        bVar7 = 0xff;
        bVar3 = FUN_0041c2b0((int)local_8);
        FUN_00435829(bVar3,bVar7);
        FUN_0043fcc9((int)local_8);
      }
      uVar4 = 1;
    }
    else {
      uVar4 = 0xffffffff;
    }
  }
  return uVar4;
}

