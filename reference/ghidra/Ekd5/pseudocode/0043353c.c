/* Ghidra pseudocode, not original source. Address: 0043353c */

void FUN_0043353c(void)

{
  undefined4 uVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined1 local_c [4];
  uint local_8;
  
  FUN_0045f710(local_c);
  FUN_0045965d((ushort *)&DAT_0048cc98,0x9d);
  FUN_0045965d((ushort *)&DAT_0048ccb4,0x9d);
  DAT_004b2c18 = CONCAT11(DAT_004b2c18._1_1_,(char)DAT_004b2c18 + '\x01');
  FUN_00433726(CONCAT22(extraout_var_00,DAT_004b2c18));
  FUN_00457428(0x9d,0xffff,1,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048ccc8,0x9d);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048cd08,0x9d);
  uVar1 = FUN_0045965d((ushort *)&DAT_0048cd40,0x9d);
  for (local_8 = 0; local_8 < 6; local_8 = local_8 + 1) {
    FUN_0043378d(CONCAT22((short)((uint)uVar1 >> 0x10),DAT_004b2c18));
    DAT_004b2c18 = CONCAT11(DAT_004b2c18._1_1_ + '\x01',(char)DAT_004b2c18);
    FUN_00433726(CONCAT22(extraout_var_01,DAT_004b2c18));
    FUN_00403340(&DAT_004b1b18,4);
    uVar1 = FUN_0042c4e0();
  }
  FUN_0044049e(DAT_004b2c0c);
  FUN_0045965d((ushort *)&DAT_0048cd58,0x9d);
  FUN_0045778f(0x9d,'\x01',1,1);
  FUN_0045965d((ushort *)&DAT_0048cd88,0x9d);
  FUN_0045778f(0x9d,'\x02',1,1);
  FUN_0045965d((ushort *)&DAT_0048cdb8,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048cdec,0x9d);
  FUN_00453e32(&DAT_004b4250);
  FUN_0043378d(CONCAT22(extraout_var,DAT_004b2c18));
  FUN_0045965d((ushort *)&DAT_0048ce24,0x9d);
  return;
}

