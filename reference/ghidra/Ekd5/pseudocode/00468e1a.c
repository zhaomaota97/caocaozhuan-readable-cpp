/* Ghidra pseudocode, not original source. Address: 00468e1a */

BOOL __cdecl FUN_00468e1a(HWND param_1,int param_2,UINT param_3,BOOL param_4)

{
  UINT UVar1;
  BOOL BVar2;
  BOOL local_8;
  
  local_8 = 0;
  UVar1 = GetDlgItemInt(param_1,param_2,&local_8,param_4);
  if ((UVar1 == param_3) && (local_8 != 0)) {
    BVar2 = 1;
  }
  else {
    BVar2 = SetDlgItemInt(param_1,param_2,param_3,param_4);
  }
  return BVar2;
}

