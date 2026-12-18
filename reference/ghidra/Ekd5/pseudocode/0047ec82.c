/* Ghidra pseudocode, not original source. Address: 0047ec82 */

void __cdecl FUN_0047ec82(int param_1,int param_2,uint param_3)

{
  BOOL BVar1;
  int nHeight;
  int iVar2;
  tagRECT local_20;
  int local_10;
  int local_c;
  int local_8;
  
  iVar2 = param_1;
  local_c = -1;
  local_10 = -1;
  DAT_004ba220 = param_2;
  DAT_004b75b8 = param_1;
  DAT_004b9e08 = param_3;
  if (DAT_004bc02c == 0) {
    BVar1 = SystemParametersInfoA(0x30,0,&local_20,0);
    if (BVar1 == 0) {
      param_1 = GetSystemMetrics(0);
      local_8 = GetSystemMetrics(1);
    }
    else {
      param_1 = local_20.right;
      local_8 = local_20.bottom;
    }
    if ((int)(&DAT_004b9220)[DAT_004bd044] < iVar2) {
      iVar2 = (&DAT_004b9220)[DAT_004bd044];
    }
    if ((int)(&DAT_004b9ae0)[DAT_004bd044] < param_2) {
      param_2 = (&DAT_004b9ae0)[DAT_004bd044];
    }
    do {
      SetWindowPos((HWND)(&DAT_004bbe80)[DAT_004bd044],(HWND)0x0,0,0,iVar2,param_2,6);
      GetClientRect((HWND)(&DAT_004bbe80)[DAT_004bd044],&local_20);
      if ((local_20.right != DAT_004b75b8) || (local_20.bottom != DAT_004ba220)) {
        if ((local_20.right == local_c) && (local_20.bottom == local_10)) break;
        local_c = local_20.right;
        iVar2 = iVar2 + (DAT_004b75b8 - local_20.right);
        param_2 = param_2 + (DAT_004ba220 - local_20.bottom);
        local_10 = local_20.bottom;
      }
    } while ((local_20.right != DAT_004b75b8) || (local_20.bottom != DAT_004ba220));
    GetWindowRect((HWND)(&DAT_004bbe80)[DAT_004bd044],&local_20);
    iVar2 = local_20.right - local_20.left;
    nHeight = local_20.bottom - local_20.top;
    if ((param_3 & 1) == 0) {
      if ((param_3 & 0x8000) != 0) {
        if (param_1 < local_20.right) {
          local_20.left = param_1 - iVar2;
        }
        if (local_8 < local_20.bottom) {
          local_20.top = local_8 - nHeight;
        }
      }
    }
    else {
      local_20.left = (param_1 - iVar2) / 2;
      local_20.top = (local_8 - nHeight) / 2;
    }
    MoveWindow((HWND)(&DAT_004bbe80)[DAT_004bd044],local_20.left,local_20.top,iVar2,nHeight,1);
  }
  return;
}

