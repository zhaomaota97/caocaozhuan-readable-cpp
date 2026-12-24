/* Ghidra pseudocode, not original source. Address: 1000d950 */


bool FUN_1000d950(void)

{
  BOOL BVar1;
  DWORD local_8;
  
  BVar1 = VirtualProtect(&DAT_10020000,0x80,2,&local_8);
  return BVar1 != 0;
}

