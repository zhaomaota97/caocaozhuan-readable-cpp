/* Ghidra pseudocode, not original source. Address: 0042830a */

undefined4 __cdecl
FUN_0042830a(ushort *param_1,ushort *param_2,short param_3,short param_4,undefined2 param_5)

{
  undefined4 in_EAX;
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_004281c7((short *)param_1,(short *)param_2,param_3,param_4,
                       CONCAT22((short)((uint)in_EAX >> 0x10),param_5));
  if (iVar1 == 0) {
    uVar2 = 0xffff;
  }
  else {
    uVar3 = FUN_004271c7(*param_1,*param_2,0,CONCAT22((short)((uint)iVar1 >> 0x10),param_3),param_4,
                         1);
    if ((uVar3 & 0xffff) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 0xffff;
    }
  }
  return uVar2;
}

