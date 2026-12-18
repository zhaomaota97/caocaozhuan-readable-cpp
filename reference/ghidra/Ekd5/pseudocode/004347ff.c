/* Ghidra pseudocode, not original source. Address: 004347ff */

void FUN_004347ff(void)

{
  uint uVar1;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined8 uVar2;
  
  if (DAT_004b2c10 == 1) {
    FUN_0045965d((ushort *)&DAT_0048d964,0x9d);
    FUN_0045778f(0x9d,'\x01',1,1);
    FUN_0045965d((ushort *)&DAT_0048d990,0x9d);
    FUN_0045778f(0x9d,'\0',1,1);
    FUN_0045965d((ushort *)&DAT_0048d9b8,0x9d);
    uVar1 = FUN_0042de12((ushort *)&DAT_0048d9e0,0);
    if ((uVar1 & 0xff) == 0) {
      FUN_0045965d((ushort *)&DAT_0048da00,0);
      FUN_0045965d((ushort *)&DAT_0048da1c,0x9d);
      FUN_0045778f(0x9d,'\x05',1,1);
      FUN_0047467a(&DAT_004b69b0,0x27,1);
      FUN_00403340(&DAT_004b1b18,10);
      FUN_0042c4e0();
      FUN_0045778f(0x9d,'\0',1,1);
      FUN_004073b8(&DAT_004a1b68,1,1);
      uVar2 = FUN_0040721b(&DAT_004a1b68,extraout_EDX);
      FUN_0043f6cd(DAT_004b2c0c,(int)((ulonglong)uVar2 >> 0x20),(uint)uVar2);
      uVar2 = FUN_0040724a(&DAT_004a1b68,extraout_EDX_00);
      FUN_0043f70e(DAT_004b2c0c,(int)((ulonglong)uVar2 >> 0x20),(uint)uVar2);
      FUN_0045778f(0,'\0',1,1);
    }
    else {
      FUN_0045965d((ushort *)&DAT_0048da34,0);
      FUN_0045965d((ushort *)&DAT_0048da60,0x9d);
      FUN_0047467a(&DAT_004b69b0,10,1);
      FUN_0040dbed(&DAT_004b0770,2000);
      FUN_0042f699(2);
    }
  }
  else if (DAT_004b2c10 == 2) {
    FUN_0045965d((ushort *)&DAT_0048da9c,0x9d);
    FUN_0045778f(0x9d,'\x01',1,1);
    FUN_0045965d((ushort *)&DAT_0048dad4,0x9d);
    FUN_0045778f(0x9d,'\0',1,1);
    FUN_0045965d((ushort *)&DAT_0048dafc,0x9d);
    uVar1 = FUN_0042de12((ushort *)&DAT_0048db24,0);
    if ((uVar1 & 0xff) == 0) {
      FUN_0045965d((ushort *)&DAT_0048db44,0);
      FUN_0045965d((ushort *)&DAT_0048db60,0x9d);
      FUN_0045778f(0x9d,'\x05',1,1);
      FUN_0047467a(&DAT_004b69b0,0x27,1);
      FUN_00403340(&DAT_004b1b18,10);
      FUN_0042c4e0();
      FUN_0045778f(0x9d,'\0',1,1);
      FUN_004073b8(&DAT_004a1b68,2,1);
      uVar2 = FUN_0040721b(&DAT_004a1b68,extraout_EDX_01);
      FUN_0043f6cd(DAT_004b2c0c,(int)((ulonglong)uVar2 >> 0x20),(uint)uVar2);
      uVar2 = FUN_0040724a(&DAT_004a1b68,extraout_EDX_02);
      FUN_0043f70e(DAT_004b2c0c,(int)((ulonglong)uVar2 >> 0x20),(uint)uVar2);
      FUN_0045778f(0,'\0',1,1);
    }
    else {
      FUN_0045965d((ushort *)&DAT_0048db78,0);
      FUN_0045965d((ushort *)&DAT_0048dba4,0x9d);
      FUN_0047467a(&DAT_004b69b0,10,1);
      FUN_0040dbed(&DAT_004b0770,4000);
      FUN_0042f699(2);
    }
  }
  else if (2 < DAT_004b2c10) {
    FUN_0045965d((ushort *)&DAT_0048dbe0,0x9d);
    FUN_0045778f(0x9d,'\x01',1,1);
    FUN_0045965d((ushort *)&DAT_0048dc1c,0x9d);
    FUN_0045778f(0x9d,'\0',1,1);
    FUN_0045965d((ushort *)&DAT_0048dc40,0x9d);
    uVar1 = FUN_0042de12((ushort *)&DAT_0048dc74,0);
    if ((byte)uVar1 < 2) {
      FUN_0045965d((ushort *)&DAT_0048dca4,0);
      FUN_0045965d((ushort *)&DAT_0048dcc0,0x9d);
      FUN_0045778f(0x9d,'\x05',1,1);
      FUN_0047467a(&DAT_004b69b0,0x27,1);
      FUN_00403340(&DAT_004b1b18,10);
      FUN_0042c4e0();
      FUN_0045778f(0x9d,'\0',1,1);
      FUN_004073b8(&DAT_004a1b68,(-((uVar1 & 0xff) != 0) & 0xfdU) + 6,1);
      uVar2 = FUN_0040721b(&DAT_004a1b68,extraout_EDX_03);
      FUN_0043f6cd(DAT_004b2c0c,(int)((ulonglong)uVar2 >> 0x20),(uint)uVar2);
      uVar2 = FUN_0040724a(&DAT_004a1b68,extraout_EDX_04);
      FUN_0043f70e(DAT_004b2c0c,(int)((ulonglong)uVar2 >> 0x20),(uint)uVar2);
      FUN_0045778f(0,'\0',1,1);
    }
    else if ((byte)uVar1 == 2) {
      FUN_0045965d((ushort *)&DAT_0048dcd8,0);
      FUN_0045965d((ushort *)&DAT_0048dd04,0x9d);
      FUN_0047467a(&DAT_004b69b0,10,1);
      FUN_0040dbed(&DAT_004b0770,10000);
      FUN_0042f699(2);
    }
  }
  FUN_0045965d((ushort *)&DAT_0048dd40,0x9d);
  return;
}

