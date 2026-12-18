/* Ghidra pseudocode, not original source. Address: 00434d33 */

void FUN_00434d33(void)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined3 extraout_var;
  
  FUN_00457428(0x9d,0xffff,0,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048dd74,0x9d);
  FUN_00457428(0x9d,0xffff,2,0,1,1);
  FUN_0045965d((ushort *)&DAT_0048ddac,0x9d);
  FUN_0045778f(0x9d,'\x02',1,1);
  FUN_0045965d((ushort *)&DAT_0048dddc,0x9d);
  FUN_0045778f(0x9d,'\x01',1,1);
  FUN_0045965d((ushort *)&DAT_0048de14,0x9d);
  FUN_0045778f(0x9d,'\0',1,1);
  FUN_0045965d((ushort *)&DAT_0048de30,0x9d);
  uVar3 = FUN_0042de12((ushort *)&DAT_0048de60,0);
  if ((uVar3 & 0xff) == 0) {
    FUN_0045965d((ushort *)&DAT_0048de80,0);
    FUN_0045965d((ushort *)&DAT_0048de94,0x9d);
    FUN_0045778f(0x9d,'\x05',1,1);
    FUN_0047467a(&DAT_004b69b0,0x27,1);
    FUN_00403340(&DAT_004b1b18,0x14);
    FUN_0042c4e0();
    FUN_0045778f(0x9d,'\0',1,1);
    for (bVar1 = 0; bVar1 < 0x68; bVar1 = bVar1 + 1) {
      uVar2 = FUN_00409600((int)(&DAT_004a1140 + (uint)bVar1 * 0x19));
      if (CONCAT31(extraout_var,uVar2) != 0) {
        uVar2 = 0;
        uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)bVar1 * 0x19));
        FUN_0040d79c(&DAT_004b0770,bVar1,(-((uVar3 & 0xff) != 2) & 4U) - 1,uVar2);
      }
    }
    FUN_0047467a(&DAT_004b69b0,0xe,1);
    FUN_0042f699(2);
  }
  else {
    FUN_0045965d((ushort *)&DAT_0048dee0,0);
    FUN_0045965d((ushort *)&DAT_0048df0c,0x9d);
    FUN_0047467a(&DAT_004b69b0,10,1);
    FUN_0040dbed(&DAT_004b0770,30000);
    FUN_0042f699(2);
  }
  return;
}

