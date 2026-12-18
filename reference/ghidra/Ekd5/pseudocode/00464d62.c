/* Ghidra pseudocode, not original source. Address: 00464d62 */

void __thiscall FUN_00464d62(void *this,int param_1,LPSTR param_2,LPRECT param_3,UINT param_4)

{
  bool bVar1;
  COLORREF CVar2;
  undefined3 extraout_var;
  int iVar3;
  COLORREF local_8;
  
  CVar2 = GetTextColor(*(HDC *)(param_1 + 0x18));
  local_8 = 0xffffffff;
  bVar1 = FUN_0040b0b8((int *)&DAT_00492e20);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    iVar3 = (**(code **)(*(int *)this + 0x20))(*(undefined4 *)(param_1 + 8));
    if ((iVar3 == 0) && (CVar2 != 0xffffff)) {
      if (*(int *)((int)this + 0x3c) == 0x1000015) {
        local_8 = 0x1000013;
      }
      else {
        local_8 = 0xffffff;
      }
    }
  }
  else if (CVar2 != 0xffffff) {
    if (*(int *)((int)this + 0x3c) == 0x1000015) {
      local_8 = 0x1000013;
    }
    else {
      local_8 = 0xffffff;
    }
  }
  FUN_0047130c(*(HDC *)(param_1 + 0x18),param_2,-1,param_3,param_4,CVar2,local_8,
               (LPDRAWTEXTPARAMS)0x0);
  return;
}

