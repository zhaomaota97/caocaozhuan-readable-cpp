/* Ghidra pseudocode, not original source. Address: 004271c7 */

uint __cdecl
FUN_004271c7(ushort param_1,ushort param_2,ushort param_3,uint param_4,short param_5,uint param_6)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  ushort uVar5;
  
  uVar5 = param_3;
  do {
    uVar4 = (uint)param_3 + (param_6 & 0xffff);
    if (uVar4 <= uVar5) {
      return uVar4 & 0xffff0000;
    }
    uVar1 = param_2 - param_5;
    while (uVar1 = uVar1 + 1, uVar2 = param_1, (uint)uVar1 < param_2 + 1) {
      for (; (uint)uVar2 < (uint)param_1 + (param_4 & 0xffff); uVar2 = uVar2 + 1) {
        uVar3 = FUN_004270d3(uVar2,uVar1,uVar5);
        if ((uVar3 & 0xff00) == 0xf000) {
          return 0xffff;
        }
      }
    }
    uVar5 = uVar5 + 1;
  } while( true );
}

