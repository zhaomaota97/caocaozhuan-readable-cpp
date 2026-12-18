/* Ghidra pseudocode, not original source. Address: 00470b00 */

void __thiscall FUN_00470b00(void *this,uint param_1,uint param_2)

{
  int iVar1;
  int local_38;
  SCROLLINFO local_34;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  FUN_00470431((void *)((int)this + 0x1c),&local_c);
  if ((local_c != 0) && (local_8 != 0)) {
    local_14 = (int)((longlong)(ulonglong)(param_1 & 0xffff) / (longlong)local_c);
    if (local_14 < 1) {
      local_14 = 1;
    }
    iVar1 = GetScrollPos(*(HWND *)((int)this + 4),1);
    local_38 = (iVar1 * *(int *)((int)this + 0xc)) / local_14;
    *(int *)((int)this + 0xc) = local_14;
    *(int *)((int)this + 0x10) = (int)((longlong)(ulonglong)(param_2 & 0xffff) / (longlong)local_8);
    local_10 = (int)(0x31 / (longlong)*(int *)((int)this + 0xc));
    if ((local_10 - *(int *)((int)this + 0x10)) + 1 < local_38) {
      local_38 = (local_10 - *(int *)((int)this + 0x10)) + 1;
    }
    LockWindowUpdate(*(HWND *)((int)this + 4));
    for (local_18 = 0; local_18 < 0x32; local_18 = local_18 + 1) {
      FUN_004703f5((void *)((int)this + local_18 * 0x34 + 0x1c),
                   local_c * (local_18 % *(int *)((int)this + 0xc)),
                   local_8 * (local_18 / *(int *)((int)this + 0xc) - local_38));
    }
    LockWindowUpdate((HWND)0x0);
    local_34.cbSize = 0x1c;
    local_34.fMask = 7;
    local_34.nMin = 0;
    local_34.nMax = local_10;
    local_34.nPage = *(UINT *)((int)this + 0x10);
    local_34.nPos = local_38;
    SetScrollInfo(*(HWND *)((int)this + 4),1,&local_34,1);
  }
  return;
}

