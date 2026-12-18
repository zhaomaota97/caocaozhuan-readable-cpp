/* Ghidra pseudocode, not original source. Address: 0047b410 */

void __cdecl FUN_0047b410(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int local_10;
  
  iVar1 = (param_1 / 0x30) * 0x30;
  iVar2 = ((param_2 + -0x28) / 0x30) * 0x30 + 0x28;
  FUN_00455f3f(&DAT_004b4250,iVar1);
  FUN_00455ef1(&DAT_004b4250,iVar1);
  FUN_00455f8d(&DAT_004b4250,iVar1);
  FUN_00455f66(&DAT_004b4250,iVar2);
  FUN_00455f18(&DAT_004b4250,iVar2);
  FUN_00455fb4(&DAT_004b4250,iVar2);
  FUN_00455e07(&DAT_004b4250,0);
  FUN_00455e2e(&DAT_004b4250,0);
  FUN_00455d93(&DAT_004b4250,0);
  FUN_00455e55(&DAT_004b4250,DAT_0048e858);
  if (DAT_0048e85c < param_2) {
    local_10 = DAT_0048e85c;
  }
  else {
    local_10 = param_2;
  }
  FUN_00455e7c(&DAT_004b4250,local_10 + -0x28);
  return;
}

