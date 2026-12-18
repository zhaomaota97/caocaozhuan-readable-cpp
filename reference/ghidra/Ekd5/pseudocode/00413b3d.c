/* Ghidra pseudocode, not original source. Address: 00413b3d */

undefined4 __cdecl FUN_00413b3d(void *param_1)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  byte local_40c [1024];
  byte *local_c;
  undefined2 local_8;
  undefined2 uStack_6;
  
  uVar2 = FUN_004183f7(param_1,4);
  _local_8 = CONCAT22(uStack_6,(short)uVar2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    local_c = (byte *)FUN_004183f7(param_1,5);
    if (local_c == (byte *)0x80000000) {
      uVar3 = 5;
    }
    else {
      FUN_004179a5(local_40c,local_c);
      cVar1 = FUN_0047fad0((byte)local_8,1);
      FUN_00418c70(&DAT_004b0770,cVar1);
      FUN_0040b940((byte)local_8,(char *)local_40c);
      uVar3 = 1;
    }
  }
  return uVar3;
}

