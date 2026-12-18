/* Ghidra pseudocode, not original source. Address: 0045f427 */

void FUN_0045f427(HWND param_1,UINT param_2,HWND param_3,uint param_4)

{
  char cVar1;
  byte bVar2;
  
  switch(param_2) {
  case 0x111:
    DefWindowProcA(param_1,param_2,(WPARAM)param_3,param_4);
    return;
  case 0x200:
    if (DAT_004b5e84 != (int *)0x0) {
      bVar2 = FUN_0045c614(DAT_004b5e84,param_4 & 0xffff,param_4 >> 0x10);
      FUN_0045cae9(DAT_004b5e84,bVar2);
    }
    break;
  case 0x202:
    if (DAT_004b5e84 != (int *)0x0) {
      FUN_0045c052((int)DAT_004b5e84);
      cVar1 = FUN_0045f7b0((int)DAT_004b5e84);
      if (cVar1 != -1) {
        bVar2 = FUN_0045f7b0((int)DAT_004b5e84);
        FUN_0045d85d(DAT_004b5e84,(uint)bVar2);
      }
    }
    break;
  case 0x205:
    if (DAT_004b5e84 != (int *)0x0) {
      FUN_0045d7af(DAT_004b5e84);
    }
  }
  FUN_0047ef5f(param_1,param_2,param_3,param_4);
  return;
}

