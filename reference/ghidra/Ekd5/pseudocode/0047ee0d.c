/* Ghidra pseudocode, not original source. Address: 0047ee0d */

undefined4 __cdecl FUN_0047ee0d(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_004bd044;
  iVar2 = (&DAT_004b9220)[DAT_004bd044];
  (&DAT_004b9220)[DAT_004bd044] = param_1;
  (&DAT_004b9ae0)[iVar1] = param_2;
  if (iVar2 != -1) {
    FUN_0047d107();
    iVar2 = FUN_0047cb16();
    if (iVar2 != 0) {
      return 0;
    }
    if (DAT_004bd044 != 0) {
      FUN_0047cae3(DAT_004bd044);
    }
  }
  return 1;
}

