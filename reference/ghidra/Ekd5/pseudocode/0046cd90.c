/* Ghidra pseudocode, not original source. Address: 0046cd90 */

undefined4 __thiscall FUN_0046cd90(void *this,LPSTR param_1,undefined1 param_2,undefined1 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*(int *)this + 0x54))(param_2,param_3);
  if (iVar1 == 0xff) {
    wsprintfA(param_1,&DAT_0048e77c);
  }
  else {
    wsprintfA(param_1,&DAT_0048e778,iVar1);
  }
  if (iVar1 == 1) {
    uVar2 = 0x100003d;
  }
  else if (iVar1 == 2) {
    uVar2 = 0x100005b;
  }
  else if (iVar1 == 3) {
    uVar2 = 0x1000026;
  }
  else {
    uVar2 = 0x100001e;
  }
  return uVar2;
}

