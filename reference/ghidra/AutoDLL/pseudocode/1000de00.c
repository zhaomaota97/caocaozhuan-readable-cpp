/* Ghidra pseudocode, not original source. Address: 1000de00 */


undefined4 __cdecl FUN_1000de00(undefined4 param_1)

{
  undefined4 uVar1;
  byte bVar2;
  code *pcVar3;
  
  bVar2 = (byte)DAT_1001e040 & 0x1f;
  pcVar3 = (code *)((DAT_1001f870 ^ DAT_1001e040) >> bVar2 |
                   (DAT_1001f870 ^ DAT_1001e040) << 0x20 - bVar2);
  if (pcVar3 == (code *)0x0) {
    return 0;
  }
  (*(code *)PTR_guard_check_icall_100161d4)(param_1);
  uVar1 = (*pcVar3)();
  return uVar1;
}

