/* Ghidra pseudocode, not original source. Address: 0041efbe */

void FUN_0041efbe(int param_1,WPARAM param_2,int *param_3)

{
  uint local_18 [4];
  int local_8;
  
  if (-1 < param_1) {
    local_8 = *param_3;
    local_18[3] = param_3[1];
    if (local_18[3] == 0x201) {
      if (DAT_00497a94 == 0) {
        local_18[0] = (uint)(ushort)DAT_004b6a68;
        local_18[2] = 0;
        local_18[1] = 0;
        mciSendCommandA((uint)DAT_00497ae0,0x806,1,(DWORD_PTR)local_18);
      }
      else if (local_8 == DAT_00497a9c) {
        DAT_00497a90 = 1;
      }
    }
  }
  CallNextHookEx(DAT_00497a98,param_1,param_2,(LPARAM)param_3);
  return;
}

