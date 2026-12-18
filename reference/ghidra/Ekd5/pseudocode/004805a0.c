/* Ghidra pseudocode, not original source. Address: 004805a0 */

int FUN_004805a0(void)

{
  byte local_104 [256];
  
  GetCurrentDirectoryA(0x100,(LPSTR)local_104);
  return (local_104[0] | 0x20) - 0x60;
}

