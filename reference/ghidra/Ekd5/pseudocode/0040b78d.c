/* Ghidra pseudocode, not original source. Address: 0040b78d */

int __fastcall FUN_0040b78d(undefined4 *param_1)

{
  BOOL BVar1;
  int local_c;
  int local_8;
  
  BVar1 = ImageList_GetIconSize((HIMAGELIST)*param_1,&local_8,&local_c);
  if (BVar1 == 0) {
    local_8 = 0;
  }
  return local_8;
}

