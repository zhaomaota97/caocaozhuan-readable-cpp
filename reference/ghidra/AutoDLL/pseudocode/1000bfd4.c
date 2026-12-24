/* Ghidra pseudocode, not original source. Address: 1000bfd4 */


uint FUN_1000bfd4(void)

{
  return *(uint *)(*(int *)((int)Self + 0x30) + 0x68) >> 8 & 0xffffff01;
}

