/* Ghidra pseudocode, not original source. Address: 0041f072 */

bool FUN_0041f072(void)

{
  MCIERROR MVar1;
  undefined4 local_20;
  undefined4 local_1c;
  char *local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_20 = 0;
  local_1c = 0;
  local_18 = s_avivideo_0048b714;
  local_14 = 0;
  local_10 = 0;
  local_c = 0;
  local_8 = 0;
  MVar1 = mciSendCommandA(0,0x803,0x2000,(DWORD_PTR)&local_20);
  return (bool)('\x01' - (MVar1 != 0));
}

