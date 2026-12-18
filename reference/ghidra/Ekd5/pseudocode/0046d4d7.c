/* Ghidra pseudocode, not original source. Address: 0046d4d7 */

void __fastcall FUN_0046d4d7(int param_1)

{
  bool bVar1;
  UINT_PTR uIDEvent;
  HCURSOR hCursor;
  BOOL BVar2;
  tagMSG local_24;
  int local_8;
  
  uIDEvent = SetTimer(*(HWND *)(param_1 + 4),0,300,(TIMERPROC)0x0);
  *(undefined4 *)(param_1 + 0x28) = 1;
  bVar1 = false;
  local_8 = 10;
  hCursor = SetCursor(DAT_00498018);
LAB_0046d525:
  do {
    while( true ) {
      if ((*(int *)(param_1 + 0x28) == 0) ||
         (BVar2 = GetMessageA(&local_24,(HWND)0x0,0,0), BVar2 == 0)) {
        SetCursor(hCursor);
        KillTimer(*(HWND *)(param_1 + 4),uIDEvent);
        return;
      }
      if (local_24.message < 0xa3) break;
      if (local_24.message < 0x114) {
        if (local_24.message == 0x113) {
          if ((local_24.hwnd == *(HWND *)(param_1 + 4)) && (!bVar1)) {
            if (local_8 == 10) {
              local_8 = 0xb;
            }
            else {
              local_8 = 10;
            }
            SetCursor((HCURSOR)(&DAT_00497ff0)[local_8]);
          }
        }
        else if (local_24.message == 0xa5) goto switchD_0046d5aa_caseD_202;
        goto switchD_0046d5aa_caseD_203;
      }
      switch(local_24.message) {
      case 0x200:
        if ((local_24.wParam & 1) == 1) {
          bVar1 = true;
          local_8 = 0xb;
        }
        else if ((local_24.wParam & 2) == 2) {
          bVar1 = true;
          local_8 = 10;
        }
        else {
          bVar1 = false;
        }
        SetCursor((HCURSOR)(&DAT_00497ff0)[local_8]);
        break;
      case 0x201:
        if (!bVar1) {
          bVar1 = true;
          local_8 = 0xb;
          SetCursor(DAT_0049801c);
        }
        break;
      case 0x202:
      case 0x205:
        goto switchD_0046d5aa_caseD_202;
      default:
        goto switchD_0046d5aa_caseD_203;
      case 0x204:
        if (!bVar1) {
          bVar1 = true;
          local_8 = 10;
          SetCursor(DAT_00498018);
        }
      }
    }
    if (local_24.message == 0xa2) {
switchD_0046d5aa_caseD_202:
      *(undefined4 *)(param_1 + 0x28) = 0;
    }
    else if (local_24.message == 0x20) {
      if (((uint)local_24.lParam >> 0x10 == 0x205) || ((uint)local_24.lParam >> 0x10 == 0x202)) {
        *(undefined4 *)(param_1 + 0x28) = 0;
      }
      SetCursor((HCURSOR)(&DAT_00497ff0)[local_8]);
      goto LAB_0046d525;
    }
switchD_0046d5aa_caseD_203:
    if (*(int *)(param_1 + 0x28) != 0) {
      TranslateMessage(&local_24);
      DispatchMessageA(&local_24);
    }
  } while( true );
}

