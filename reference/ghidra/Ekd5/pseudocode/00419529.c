/* Ghidra pseudocode, not original source. Address: 00419529 */

void __cdecl FUN_00419529(undefined4 param_1)

{
  CHAR local_84 [128];
  
  wsprintfA(local_84,&DAT_0048b45c,param_1);
  MessageBoxA(DAT_004b6a68,local_84,&DAT_0048b460,0x2030);
  FUN_00474ba7();
  return;
}

