/* Ghidra pseudocode, not original source. Address: 0045f201 */

void FUN_0045f201(HWND param_1,uint param_2,HWND param_3,uint param_4)

{
  char cVar1;
  byte bVar2;
  HWND pHVar3;
  undefined4 uVar4;
  POINT local_28;
  POINT local_20;
  POINT local_18;
  byte local_10;
  POINT local_c;
  
  if (param_2 < 0x201) {
    if (param_2 == 0x200) {
      if (DAT_004b5e84 != (int *)0x0) {
        pHVar3 = GetCapture();
        if (pHVar3 == param_1) {
          local_18.x = param_4 & 0xffff;
          local_18.y = param_4 >> 0x10;
          FUN_0045e002(DAT_004b5e84,&local_18);
        }
        else {
          uVar4 = FUN_0045c57a(DAT_004b5e84,param_4 & 0xffff,param_4 >> 0x10);
          local_10 = (byte)uVar4;
          FUN_0045cae9(DAT_004b5e84,local_10);
        }
      }
    }
    else if (param_2 == 0x111) {
      DefWindowProcA(param_1,0x111,(WPARAM)param_3,param_4);
      return;
    }
  }
  else {
    switch(param_2) {
    case 0x201:
      local_c.x = param_4 & 0xffff;
      local_c.y = param_4 >> 0x10;
      FUN_0045dfa6(DAT_004b5e84,&local_c);
      break;
    case 0x202:
      if (DAT_004b5e84 != (int *)0x0) {
        pHVar3 = GetCapture();
        if (pHVar3 == param_1) {
          local_20.x = param_4 & 0xffff;
          local_20.y = param_4 >> 0x10;
          FUN_0045e063(DAT_004b5e84,&local_20);
        }
        else {
          FUN_0045c052((int)DAT_004b5e84);
          cVar1 = FUN_0045f7b0((int)DAT_004b5e84);
          if (cVar1 != -1) {
            bVar2 = FUN_0045f7b0((int)DAT_004b5e84);
            FUN_0045d85d(DAT_004b5e84,(uint)bVar2);
          }
        }
      }
      break;
    case 0x205:
      if (DAT_004b5e84 != (int *)0x0) {
        FUN_0045d7af(DAT_004b5e84);
      }
      break;
    case 0x215:
      local_28.x = -1;
      local_28.y = -1;
      FUN_0045e063(DAT_004b5e84,&local_28);
    }
  }
  FUN_0047ef5f(param_1,param_2,param_3,param_4);
  return;
}

