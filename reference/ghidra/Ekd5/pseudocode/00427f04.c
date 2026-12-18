/* Ghidra pseudocode, not original source. Address: 00427f04 */

undefined4 __cdecl FUN_00427f04(byte *param_1,ushort *param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = *param_1;
  bVar2 = (&DAT_0048b9d8)[bVar1];
  *param_2 = (ushort)bVar2;
  return CONCAT31((int3)(CONCAT22((short)((uint)param_1 >> 0x10),(ushort)bVar2) >> 8),bVar1);
}

