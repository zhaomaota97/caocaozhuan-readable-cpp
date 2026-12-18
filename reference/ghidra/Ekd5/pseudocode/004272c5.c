/* Ghidra pseudocode, not original source. Address: 004272c5 */

void __cdecl FUN_004272c5(short *param_1,short *param_2,short param_3)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  ushort uVar6;
  
  sVar2 = *param_1;
  sVar3 = *param_2;
  sVar4 = *param_1;
  sVar5 = *param_2;
  uVar6 = FUN_00426bb6(8);
  sVar1 = DAT_0049ceb6 * 8;
  *param_1 = sVar2 * 8 + sVar3 * -8 + -8 + (short)(((uint)uVar6 << 3) / 2) + DAT_0049ceb4 * -8;
  *param_2 = ((sVar4 + sVar5) * 4 + param_3 * -8) - (sVar1 + -8);
  return;
}

