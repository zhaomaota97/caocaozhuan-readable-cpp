/* Ghidra pseudocode, not original source. Address: 004745b1 */

void __thiscall FUN_004745b1(void *this,uint param_1,undefined4 param_2)

{
  ushort uVar1;
  
  if (param_1 < 0x16) {
    FUN_00418d20(&DAT_004b0770,(char)param_1);
    uVar1 = FUN_0042a910((undefined2 *)&DAT_004b0770);
    if ((uVar1 & 0x2000) != 0) {
      FUN_00474458(this,param_1,param_2);
    }
  }
  return;
}

