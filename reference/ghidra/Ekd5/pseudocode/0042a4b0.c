/* Ghidra pseudocode, not original source. Address: 0042a4b0 */

void __thiscall FUN_0042a4b0(void *this,undefined2 param_1)

{
  undefined4 in_EAX;
  undefined *puVar1;
  
  puVar1 = FUN_00426871(CONCAT22((short)((uint)in_EAX >> 0x10),param_1));
  *(undefined **)((int)this + 0x34) = puVar1;
  *(ushort *)((int)this + 0x2a) = (ushort)(byte)puVar1[1];
  return;
}

