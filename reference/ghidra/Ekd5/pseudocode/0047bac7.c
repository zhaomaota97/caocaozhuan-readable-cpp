/* Ghidra pseudocode, not original source. Address: 0047bac7 */

LONG * __cdecl FUN_0047bac7(LONG *param_1)

{
  int iVar1;
  int iVar2;
  int local_28;
  tagRECT local_14;
  
  iVar1 = GetSystemMetrics(0x37);
  iVar2 = GetSystemMetrics(4);
  local_28 = FUN_00451a60(0x4b4250);
  local_28 = iVar1 + iVar2 + local_28;
  iVar1 = GetSystemMetrics(1);
  if (local_28 + 0x180 < local_28 + ((iVar1 - local_28) / 0x30) * 0x30) {
    local_28 = local_28 + 0x180;
  }
  else {
    local_28 = local_28 + ((iVar1 - local_28) / 0x30) * 0x30;
  }
  local_14.left = 0;
  local_14.top = 0;
  local_14.right = 0x270;
  local_14.bottom = local_28;
  AdjustWindowRect(&local_14,0x23f0000,0);
  *param_1 = local_14.left;
  param_1[1] = local_14.top;
  param_1[2] = local_14.right;
  param_1[3] = local_14.bottom;
  return param_1;
}

