/* Ghidra pseudocode, not original source. Address: 004710c8 */

undefined4 __cdecl
FUN_004710c8(HDC param_1,HWND param_2,COLORREF param_3,LONG *param_4,int param_5,LONG *param_6)

{
  uint uVar1;
  DWORD DVar2;
  undefined4 uVar3;
  int iVar4;
  HBRUSH hbr;
  tagPOINT local_20;
  HWND local_18;
  tagRECT local_14;
  
  FUN_0040b540(&DAT_00492e08,param_1,1);
  local_18 = param_2;
  while( true ) {
    uVar1 = GetWindowLongA(local_18,-0x10);
    if ((uVar1 & 0x40000000) != 0x40000000) break;
    local_18 = GetParent(local_18);
  }
  local_20.x = 0;
  local_20.y = 0;
  if (param_6 == (LONG *)0x0) {
    ClientToScreen(param_2,&local_20);
    ScreenToClient(local_18,&local_20);
  }
  else {
    local_20.x = *param_6;
    local_20.y = param_6[1];
  }
  if (param_4 == (LONG *)0x0) {
    GetClientRect(param_2,&local_14);
  }
  else {
    local_14.left = *param_4;
    local_14.top = param_4[1];
    local_14.right = param_4[2];
    local_14.bottom = param_4[3];
  }
  if ((DAT_004b66a4 & 1) == 0) {
    DAT_004b66a4 = DAT_004b66a4 | 1;
    FUN_0040ac82(&DAT_004b6058,8,5);
    FUN_00481100(0x47127c);
  }
  if ((DAT_004b66a4 & 2) == 0) {
    DAT_004b66a4 = DAT_004b66a4 | 2;
    FUN_0040ac82(&DAT_004b6598,1,1);
    FUN_00481100(0x47126d);
  }
  DVar2 = GetSysColor(0xf);
  if (param_3 == DVar2) {
    uVar3 = FUN_0040ad27(&DAT_004b6058,param_1,param_3,&local_14.left,&local_20.x,param_5);
  }
  else {
    iVar4 = FUN_0040ad27(&DAT_004b6598,param_1,param_3,&local_14.left,&local_20.x,param_5);
    if (iVar4 == 0) {
      hbr = CreateSolidBrush(param_3);
      FillRect(param_1,&local_14,hbr);
      DeleteObject(hbr);
    }
    uVar3 = 1;
  }
  return uVar3;
}

