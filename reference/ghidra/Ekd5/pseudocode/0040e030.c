/* Ghidra pseudocode, not original source. Address: 0040e030 */

undefined2 * __thiscall FUN_0040e030(void *this,undefined2 *param_1,uint param_2)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)((int)this + (param_2 & 0xff) * 3 + 0x2e);
  *param_1 = *puVar1;
  *(undefined1 *)(param_1 + 1) = *(undefined1 *)(puVar1 + 1);
  return param_1;
}

