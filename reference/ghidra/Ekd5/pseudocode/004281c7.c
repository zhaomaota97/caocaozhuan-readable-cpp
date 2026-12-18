/* Ghidra pseudocode, not original source. Address: 004281c7 */

undefined4 __cdecl
FUN_004281c7(short *param_1,short *param_2,short param_3,short param_4,uint param_5)

{
  short sVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  
  sVar5 = param_4 + -1;
  sVar1 = (*param_2 + *(short *)(&DAT_0048b8b0 + (param_5 & 0xffff) * 2)) - sVar5;
  sVar2 = *param_1 + *(short *)(&DAT_0048b8c0 + (param_5 & 0xffff) * 2);
  sVar3 = sVar2 + param_3 + -1;
  if (((((-1 < sVar2) && (uVar4 = FUN_00426bb6(2), (int)sVar2 < (int)(uint)uVar4)) && (-1 < sVar3))
      && ((uVar4 = FUN_00426bb6(2), (int)sVar3 < (int)(uint)uVar4 && (-1 < sVar1)))) &&
     ((uVar4 = FUN_00426bb6(4), (int)sVar1 < (int)(uint)uVar4 &&
      ((-1 < (short)(sVar1 - sVar5) &&
       (uVar4 = FUN_00426bb6(4), (int)(short)(sVar1 - sVar5) < (int)(uint)uVar4)))))) {
    *param_1 = sVar2;
    *param_2 = sVar1 + sVar5;
    return 1;
  }
  return 0;
}

