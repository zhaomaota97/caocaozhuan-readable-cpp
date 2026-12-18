/* Ghidra pseudocode, not original source. Address: 0045daa5 */

void __fastcall FUN_0045daa5(int param_1)

{
  CHAR local_1c [24];
  
  wsprintfA(local_1c,&DAT_0048e460,*(undefined4 *)(param_1 + 0x108),*(undefined4 *)(param_1 + 0x10c)
           );
  SendDlgItemMessageA(*(HWND *)(param_1 + 0x88),0x56c,0xc,0,(LPARAM)local_1c);
  return;
}

