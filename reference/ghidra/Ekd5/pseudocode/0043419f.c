/* Ghidra pseudocode, not original source. Address: 0043419f */

void FUN_0043419f(void)

{
  undefined4 uVar1;
  undefined2 extraout_var;
  undefined1 *puVar2;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined2 extraout_var_03;
  undefined4 extraout_EDX;
  undefined2 uVar4;
  undefined4 extraout_EDX_00;
  undefined2 extraout_var_04;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar3;
  undefined4 extraout_EDX_03;
  undefined2 extraout_var_05;
  undefined1 local_c;
  byte bStack_b;
  uint local_8;
  
  uVar1 = FUN_0045f710(&local_c);
  FUN_00433726(CONCAT22((short)((uint)uVar1 >> 0x10),DAT_004b2c18));
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d4a8,0x9d);
  FUN_00457428(0x9d,0xffff,1,0,1,1);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_00457428(0x9d,0xffff,3,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d4c0,0x9d);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d4dc,0x9d);
  FUN_0045778f(0x9d,'\x01',1,1);
  FUN_0045965d((ushort *)&DAT_0048d524,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d554,0x9d);
  FUN_0045965d((ushort *)&DAT_0048d584,0x9d);
  uVar1 = extraout_EDX;
  for (local_8 = 0; uVar4 = (undefined2)((uint)uVar1 >> 0x10), local_8 < 2; local_8 = local_8 + 1) {
    FUN_0043378d(CONCAT22(uVar4,DAT_004b2c18));
    DAT_004b2c18 = CONCAT11(DAT_004b2c18._1_1_ + -1,(char)DAT_004b2c18);
    FUN_00433726(CONCAT22(extraout_var_01,DAT_004b2c18));
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
    uVar1 = extraout_EDX_00;
  }
  FUN_0043378d(CONCAT22(uVar4,DAT_004b2c18));
  DAT_004b2c18 = CONCAT11(DAT_004b2c18._1_1_,(char)DAT_004b2c18 + '\x01');
  FUN_00433726(CONCAT22(extraout_var_02,DAT_004b2c18));
  FUN_00457428(0x9d,0xffff,1,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d5a0,0x9d);
  FUN_0047467a(&DAT_004b69b0,0,1);
  FUN_0043378d(CONCAT22(extraout_var_04,DAT_004b2c18));
  FUN_0045576d(&DAT_004b4250,(byte *)&DAT_004b2c18,0);
  FUN_00433726(CONCAT22(extraout_var,DAT_004b2c18));
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d5d0,0x9d);
  FUN_0045778f(0x9d,'\x05',1,1);
  FUN_0045965d((ushort *)&DAT_0048d614,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d64c,0x9d);
  FUN_0045778f(0x9d,'\x02',1,1);
  FUN_0045965d((ushort *)&DAT_0048d67c,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d6a8,0x9d);
  FUN_0045778f(0x9d,'\x01',1,1);
  FUN_0045965d((ushort *)&DAT_0048d6dc,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d720,0x9d);
  FUN_0047467a(&DAT_004b69b0,1,1);
  FUN_00453e32(&DAT_004b4250);
  FUN_00453b13(&DAT_004b4250);
  puVar2 = (undefined1 *)FUN_00403360(DAT_004b2c14);
  FUN_004065a0(&local_c,puVar2);
  FUN_00459487(0x9d,(char)_local_c + 1,bStack_b,0xffff);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d748,0x9d);
  FUN_00457428(0x9d,0xffff,3,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d774,0x9d);
  uVar1 = extraout_ECX;
  uVar3 = extraout_EDX_01;
  for (local_8 = 0; local_8 < 2; local_8 = local_8 + 1) {
    FUN_0043378d(CONCAT22((short)((uint)uVar1 >> 0x10),DAT_004b2c18));
    DAT_004b2c18 = CONCAT11(DAT_004b2c18._1_1_,(char)DAT_004b2c18 + -1);
    FUN_00433726(CONCAT22(extraout_var_00,DAT_004b2c18));
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
    uVar1 = extraout_ECX_00;
    uVar3 = extraout_EDX_02;
  }
  for (local_8 = 0; local_8 < 2; local_8 = local_8 + 1) {
    FUN_0043378d(CONCAT22((short)((uint)uVar3 >> 0x10),DAT_004b2c18));
    DAT_004b2c18 = CONCAT11(DAT_004b2c18._1_1_ + '\x01',(char)DAT_004b2c18);
    FUN_00433726(CONCAT22(extraout_var_03,DAT_004b2c18));
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
    uVar3 = extraout_EDX_03;
  }
  FUN_0044049e(DAT_004b2c04);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d794,0x9d);
  FUN_0045778f(0x9d,'\x05',1,1);
  FUN_0045965d((ushort *)&DAT_0048d7c8,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d7fc,0x9d);
  FUN_00453e32(&DAT_004b4250);
  FUN_0043378d(CONCAT22(extraout_var_05,DAT_004b2c18));
  FUN_0045965d((ushort *)&DAT_0048d83c,0x9d);
  FUN_00457428(0x9d,0xffff,0,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d858,0x9d);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048d888,0x9d);
  FUN_0045778f(0x9d,'\x02',1,1);
  FUN_0045965d((ushort *)&DAT_0048d8b4,0x9d);
  FUN_0045778f(0x9d,'\x01',1,1);
  FUN_0045965d((ushort *)&DAT_0048d8e4,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d91c,0x9d);
  return;
}

