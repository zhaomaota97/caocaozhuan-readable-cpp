/* Ghidra pseudocode, not original source. Address: 1000e07a */


undefined4 __cdecl FUN_1000e07a(FILE *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int local_2c [10];
  
  uVar2 = 0;
  FUN_100074a0(local_2c,(undefined4 *)0x0);
  if (param_1 == (FILE *)0x0) {
    uVar2 = FUN_1000df71('\0');
    goto LAB_1000e0d1;
  }
  iVar1 = FUN_1000e011(param_1,local_2c);
  if (iVar1 == 0) {
    if (((uint)param_1->_flag >> 0xb & 1) == 0) goto LAB_1000e0d1;
    iVar1 = __fileno(param_1);
    iVar1 = __commit(iVar1);
    if (iVar1 == 0) goto LAB_1000e0d1;
  }
  uVar2 = 0xffffffff;
LAB_1000e0d1:
  FUN_10007500(local_2c);
  return uVar2;
}

