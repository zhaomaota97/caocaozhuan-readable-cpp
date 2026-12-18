/* Ghidra pseudocode, not original source. Address: 00475b17 */

void __cdecl FUN_00475b17(uint param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  SendMessageA(DAT_004b6a8c,0x401,0x65,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x66,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x6b,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x69,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x9cd3,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x9cd6,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x9cd7,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x6a,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x6c,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x6d,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x6e,param_1 & 0xffff);
  SendMessageA(DAT_004b6a8c,0x401,0x6f,param_1 & 0xffff);
  if (param_1 != 0) {
    bVar1 = FUN_0040b922();
    if (CONCAT31(extraout_var,bVar1) == 0) {
      SendMessageA(DAT_004b6a8c,0x401,0x6c,0);
      SendMessageA(DAT_004b6a8c,0x401,0x6d,0);
      SendMessageA(DAT_004b6a8c,0x401,0x6e,0);
      SendMessageA(DAT_004b6a8c,0x401,0x6f,0);
    }
  }
  return;
}

