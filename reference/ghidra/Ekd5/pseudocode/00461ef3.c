/* Ghidra pseudocode, not original source. Address: 00461ef3 */

void __cdecl FUN_00461ef3(char *param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  char local_c [8];
  
  if (param_2 == 0xff) {
LAB_00461f32:
    FUN_0047fc7d(param_1,&DAT_004b68fc);
  }
  else {
    iVar2 = FUN_0040c76e((uint)(&DAT_004a1140 + param_2 * 0x19));
    if (iVar2 == 0) {
      bVar1 = FUN_00409540((int)(&DAT_004a1140 + param_2 * 0x19));
      if (bVar1 < 0x12) goto LAB_00461f32;
    }
    uVar3 = FUN_004621bb(param_2,local_c);
    if (uVar3 == 0) {
      uVar3 = FUN_0040c812((uint)(&DAT_004a1140 + param_2 * 0x19));
      wsprintfA(param_1,(&PTR_DAT_0048bc50)[uVar3 & 0xff]);
    }
    else if (uVar3 == 0xff) {
      pcVar4 = local_c;
      uVar3 = FUN_0040c812((uint)(&DAT_004a1140 + param_2 * 0x19));
      wsprintfA(param_1,s__s___s__0048e660,(&PTR_DAT_0048bc50)[uVar3 & 0xff],pcVar4);
    }
    else {
      pcVar4 = local_c;
      uVar3 = FUN_0040c812((uint)(&DAT_004a1140 + param_2 * 0x19));
      wsprintfA(param_1,s__s__s_0048e668,(&PTR_DAT_0048bc50)[uVar3 & 0xff],pcVar4);
    }
  }
  return;
}

