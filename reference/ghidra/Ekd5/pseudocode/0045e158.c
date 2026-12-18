/* Ghidra pseudocode, not original source. Address: 0045e158 */

void FUN_0045e158(uint param_1,undefined4 param_2,byte param_3,int param_4)

{
  undefined4 uVar1;
  byte *local_c;
  byte *local_8;
  
  local_c = (byte *)0x0;
  local_8 = (byte *)0x0;
  if (param_4 != 0) {
    uVar1 = FUN_00480ff0(0);
    local_c = (byte *)FUN_00480fe0(0x580);
    local_8 = (byte *)FUN_00480fe0(0x580);
    FUN_00480ff0(uVar1);
    if ((local_c != (byte *)0x0) && (local_8 != (byte *)0x0)) {
      FUN_0047e251(*(int *)(&DAT_00486798 + (param_1 & 0xff) * 0x10),
                   *(int *)(&DAT_0048679c + (param_1 & 0xff) * 0x10),0x58,0x10,(char *)local_c);
      FUN_0047e251(*(int *)(&DAT_00486798 + (param_1 & 0xff) * 0x10) + 2,
                   *(int *)(&DAT_0048679c + (param_1 & 0xff) * 0x10) + 4,0x58,0x10,(char *)local_8);
      FUN_0047e09b(*(byte **)(&DAT_00486798 + (param_1 & 0xff) * 0x10),
                   *(HGLOBAL *)(&DAT_0048679c + (param_1 & 0xff) * 0x10),0x58,0x10,local_8);
    }
  }
  FUN_0047d1f1(0,0x1f,0);
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_0040ec84(&DAT_00492f38,param_3);
  MoveToXY(&DAT_00492f38,
           (int)(*(int *)(&DAT_00486798 + (param_1 & 0xff) * 0x10) + 4 +
                (*(int *)(&DAT_00486798 + (param_1 & 0xff) * 0x10) + 4 >> 0x1f & 7U)) >> 3,
           *(int *)(&DAT_0048679c + (param_1 & 0xff) * 0x10));
  FUN_0040faa0();
  FUN_0040ec84(&DAT_00492f38,0x12);
  if (((param_4 != 0) && (local_c != (byte *)0x0)) && (local_8 != (byte *)0x0)) {
    FUN_0047e251(*(int *)(&DAT_00486798 + (param_1 & 0xff) * 0x10),
                 *(int *)(&DAT_0048679c + (param_1 & 0xff) * 0x10),0x58,0x10,(char *)local_8);
    FUN_0047e09b(*(byte **)(&DAT_00486798 + (param_1 & 0xff) * 0x10),
                 *(HGLOBAL *)(&DAT_0048679c + (param_1 & 0xff) * 0x10),0x58,0x10,local_c);
    FUN_0047e09b((byte *)(*(int *)(&DAT_00486798 + (param_1 & 0xff) * 0x10) + 2),
                 (HGLOBAL)(*(int *)(&DAT_0048679c + (param_1 & 0xff) * 0x10) + 4),0x58,0x10,local_8)
    ;
  }
  if (local_c != (byte *)0x0) {
    FUN_00481020(local_c);
    FUN_00481020(local_8);
  }
  return;
}

