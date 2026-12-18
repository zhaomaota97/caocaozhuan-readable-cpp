/* Ghidra pseudocode, not original source. Address: 00402f21 */

int __fastcall FUN_00402f21(int param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  
  bVar1 = *(byte *)(param_1 + 0x1c);
  bVar2 = *(byte *)(param_1 + 0x1d);
  iVar4 = FUN_004036c0(param_1);
  bVar3 = *(byte *)(param_1 + 0x1e);
  iVar5 = FUN_004036c0(param_1);
  return (uint)bVar1 * 0x14 + 0x14 + (uint)bVar2 * iVar4 + (uint)bVar3 * iVar5 +
         (uint)*(byte *)(param_1 + 0x1f) * 0x300;
}

