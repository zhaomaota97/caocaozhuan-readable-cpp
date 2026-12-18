/* Ghidra pseudocode, not original source. Address: 0046b931 */

void __fastcall FUN_0046b931(undefined4 *param_1)

{
  UINT uValue;
  HWND pHVar1;
  undefined **ppuVar2;
  BOOL bSigned;
  HWND *ppHVar3;
  HWND local_c;
  HWND local_8;
  
  FUN_004623a6((HWND)*param_1,(HWND)param_1[1]);
  bSigned = 0;
  uValue = FUN_0040e1d0(0x4b0770);
  SetDlgItemInt((HWND)*param_1,0x475,uValue,bSigned);
  pHVar1 = GetDlgItem((HWND)*param_1,0x56e);
  FUN_0046280a(param_1 + 0x1de,pHVar1);
  local_c = GetDlgItem((HWND)*param_1,0x5b1);
  local_8 = GetDlgItem((HWND)*param_1,0x3eb);
  ppHVar3 = &local_c;
  ppuVar2 = &PTR_DAT_00486c78;
  pHVar1 = GetDlgItem((HWND)*param_1,0x56e);
  FUN_00472281(pHVar1,(int)ppuVar2,(int)ppHVar3);
  return;
}

