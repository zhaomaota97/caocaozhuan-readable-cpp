/* Ghidra pseudocode, not original source. Address: 00461b6a */

int __cdecl FUN_00461b6a(HWND param_1,LPRECT param_2)

{
  BOOL BVar1;
  tagPOINT local_14;
  HWND local_c;
  int local_8;
  
  local_c = GetParent(param_1);
  local_14.x = 0;
  local_14.y = 0;
  local_8 = 1;
  BVar1 = ClientToScreen(param_1,&local_14);
  local_8 = local_8 * BVar1;
  BVar1 = ScreenToClient(local_c,&local_14);
  local_8 = local_8 * BVar1;
  BVar1 = GetClientRect(param_1,param_2);
  param_2->left = param_2->left + local_14.x;
  param_2->right = param_2->right + local_14.x;
  param_2->top = param_2->top + local_14.y;
  param_2->bottom = param_2->bottom + local_14.y;
  return local_8 * BVar1;
}

