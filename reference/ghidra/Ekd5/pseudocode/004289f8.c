/* Ghidra pseudocode, not original source. Address: 004289f8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * __cdecl FUN_004289f8(undefined2 *param_1)

{
  short sVar1;
  ushort uVar2;
  undefined *puVar3;
  uint *puVar4;
  uint *puVar5;
  uint local_10;
  uint local_c;
  ushort local_8;
  undefined2 uStack_6;
  
  sVar1 = FUN_0042a910(param_1);
  uVar2 = FUN_0042896a(sVar1);
  _local_8 = CONCAT22(uStack_6,uVar2);
  if (uVar2 == 0xffff) {
    puVar3 = (undefined *)0x0;
  }
  else {
    puVar5 = &local_10;
    puVar4 = &local_c;
    puVar3 = FUN_00426aa8((uint)uVar2);
    FUN_0042ae90(puVar3,(undefined2 *)puVar4,(undefined2 *)puVar5);
    _DAT_0049ced8 = local_c & 0xffff;
    _DAT_0049cedc = local_10 & 0xffff;
    puVar3 = &DAT_0049ced8;
  }
  return puVar3;
}

