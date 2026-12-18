/* Ghidra pseudocode, not original source. Address: 004337f4 */

void FUN_004337f4(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 extraout_var_00;
  undefined1 *puVar3;
  undefined2 extraout_var_01;
  undefined3 extraout_var;
  byte *pbVar5;
  undefined2 *puVar6;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined4 extraout_EDX;
  undefined2 extraout_var_04;
  uint uVar7;
  undefined1 uVar8;
  int iVar9;
  undefined2 local_8;
  uint uVar4;
  
  FUN_0045f710(&local_8);
  FUN_0045965d((ushort *)&DAT_0048ce3c,0x9d);
  FUN_00433726(CONCAT22(extraout_var_00,DAT_004b2c18));
  puVar3 = (undefined1 *)FUN_00403360(DAT_004b2c14);
  FUN_004065a0(&local_8,puVar3);
  FUN_00459487(0x9d,(char)local_8 + 1,local_8._1_1_,0xffff);
  FUN_00457428(0x9d,0xffff,3,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048ce58,0x9d);
  FUN_00403340(&DAT_004b1b18,4);
  FUN_0042c4e0();
  FUN_0043378d(CONCAT22(extraout_var_01,DAT_004b2c18));
  DAT_004b2c18 = CONCAT11(DAT_004b2c18._1_1_,(char)DAT_004b2c18 + -1);
  FUN_00433726(CONCAT22(extraout_var_03,DAT_004b2c18));
  FUN_0044049e(DAT_004b2c04);
  FUN_0045965d((ushort *)&DAT_0048ce7c,0x9d);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048cea8,0x9d);
  FUN_0045965d((ushort *)&DAT_0048cedc,0x9d);
  FUN_0045778f(0x9d,'\x02',1,1);
  FUN_0045965d((ushort *)&DAT_0048cf24,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048cf58,0x9d);
  FUN_0045778f(0x9d,'\x05',1,1);
  FUN_0045965d((ushort *)&DAT_0048cf78,0x9d);
  FUN_00457428(0x9d,0xffff,3,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048cfc0,0x9d);
  FUN_0047467a(&DAT_004b69b0,0,1);
  iVar9 = 1;
  uVar8 = 0xff;
  uVar2 = 0xff;
  uVar7 = 0;
  bVar1 = FUN_0043f74f(DAT_004b2c04);
  uVar4 = CONCAT31(extraout_var,bVar1);
  pbVar5 = (byte *)FUN_00403360((int)DAT_004b2c04);
  FUN_00438308(DAT_004b2c04,pbVar5,uVar4,uVar7,uVar2,uVar8,iVar9);
  FUN_004350f0(&DAT_004b4250,1);
  iVar9 = 0;
  uVar2 = FUN_0043f8be(DAT_004b2c04,extraout_EDX);
  puVar6 = (undefined2 *)FUN_00403360((int)DAT_004b2c04);
  FUN_004539dc(&DAT_004b4250,CONCAT22((short)((uint)puVar6 >> 0x10),*puVar6),uVar2,iVar9);
  FUN_00453e32(&DAT_004b4250);
  FUN_00453b13(&DAT_004b4250);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048cff0,0x9d);
  FUN_0045778f(0x9d,'\x06',1,1);
  FUN_0045965d((ushort *)&DAT_0048d030,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d050,0x9d);
  FUN_0045965d((ushort *)&DAT_0048d09c,0x9d);
  FUN_0047467a(&DAT_004b69b0,2,1);
  FUN_004350f0(&DAT_004b4250,0);
  iVar9 = 0;
  uVar2 = 0xff;
  puVar6 = (undefined2 *)FUN_00403360((int)DAT_004b2c04);
  FUN_004539dc(&DAT_004b4250,CONCAT22(extraout_var_02,*puVar6),uVar2,iVar9);
  FUN_00453b13(&DAT_004b4250);
  FUN_0045778f(0x9d,'\x01',1,1);
  FUN_0045965d((ushort *)&DAT_0048d0d0,0x9d);
  FUN_0045778f(0x9d,'\x02',1,1);
  FUN_0045965d((ushort *)&DAT_0048d10c,0x9d);
  FUN_0043378d(CONCAT22(extraout_var_04,DAT_004b2c18));
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048d158,0x9d);
  return;
}

