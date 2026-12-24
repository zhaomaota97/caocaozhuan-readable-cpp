/* Ghidra pseudocode, not original source. Address: 10002570 */


LRESULT FUN_10002570(HWND param_1,uint param_2,uint param_3,LONG *param_4)

{
  HWND hWnd;
  undefined1 uVar1;
  int *piVar2;
  uint uVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  LPVOID lpBaseAddress;
  HANDLE hProcess;
  BOOL BVar6;
  WPARAM WVar7;
  LRESULT LVar8;
  uint uVar9;
  LPCVOID pvVar10;
  LPCWSTR lpString;
  bool bVar11;
  uint *lpBuffer;
  SIZE_T nSize;
  HWND *lpNumberOfBytesWritten;
  
  hWnd = param_1;
  piVar2 = (int *)GetWindowLongW(param_1,-0x15);
  uVar9 = param_2;
  if (param_2 < 0x82) {
    if (param_2 == 0x81) {
      SetWindowLongW(hWnd,-0x15,*param_4);
      return 1;
    }
    if (param_2 == 1) {
      DAT_1001ef08 = hWnd;
      piVar2 = (int *)*param_4;
      FUN_100021d0((int)piVar2);
      param_4 = (LONG *)0x0;
      uVar9 = 0;
      do {
        if ((piVar2 == (int *)0x0) || ((char)piVar2[1] == '\0')) {
LAB_10002605:
          uVar1 = 0;
        }
        else {
          pvVar10 = (LPCVOID)(*piVar2 + 0xabfa1 + uVar9);
          uVar3 = FUN_10002a90(pvVar10,(LPCVOID)0x1);
          puVar4 = (undefined1 *)(-(uint)((uVar3 & 0xff) != 0) & (uint)pvVar10);
          if (puVar4 == (undefined1 *)0x0) goto LAB_10002605;
          uVar1 = *puVar4;
        }
        *(undefined1 *)((int)(param_4 + 8) + (int)piVar2) = uVar1;
        uVar9 = uVar9 + 0x1b;
        param_4 = (LONG *)((int)param_4 + 1);
        if (0x596 < uVar9) {
          FUN_100028c0(piVar2,0);
          FUN_10002d20(piVar2);
          return 0;
        }
      } while( true );
    }
    if (param_2 == 0x10) {
switchD_100026b1_caseD_3ee:
      DestroyWindow(hWnd);
      return 0;
    }
  }
  else if (param_2 == 0x82) {
    if (DAT_1001ef08 == hWnd) {
      DAT_1001ef08 = (HWND)0x0;
    }
    FUN_10002f2b(piVar2);
    SetWindowLongW(hWnd,-0x15,0);
  }
  else if (param_2 == 0x111) {
    if (piVar2 != (int *)0x0) {
      if ((param_3 & 0xffff) == 0x3e9) {
        if (param_3 >> 0x10 == 1) {
          FUN_10002d20(piVar2);
          return 0;
        }
      }
      else if (param_3 >> 0x10 == 0) {
        switch(param_3 & 0xffff) {
        case 0x3eb:
          FUN_10001ff0(piVar2);
          return 0;
        case 0x3ec:
          BVar6 = IsWindow((HWND)piVar2[2]);
          if ((BVar6 != 0) && (WVar7 = SendMessageW((HWND)piVar2[2],0x188,0,0), -1 < (int)WVar7)) {
            uVar9 = SendMessageW((HWND)piVar2[2],0x199,WVar7,0);
            if (((int)uVar9 < 0) || (0x34 < uVar9)) {
              uVar9 = 0xffffffff;
            }
            if ((-1 < (int)uVar9) &&
               (uVar5 = FUN_10002e20(piVar2,uVar9,*(byte *)(uVar9 + 0x20 + (int)piVar2)),
               (char)uVar5 != '\0')) {
              FUN_100028c0(piVar2,uVar9);
              FUN_10002d20(piVar2);
              BVar6 = IsWindow((HWND)piVar2[7]);
              if (BVar6 != 0) {
                SetWindowTextW((HWND)piVar2[7],L"已恢复该兵种打开编辑器时的值。");
                return 0;
              }
            }
          }
          break;
        case 0x3ed:
          param_4 = (LONG *)CONCAT13(1,param_4._0_3_);
          param_2 = 0;
          uVar9 = 0;
          do {
            param_3 = CONCAT31(param_3._1_3_,*(undefined1 *)((int)piVar2 + param_2 + 0x20));
            if ((char)piVar2[1] == '\0') {
LAB_100027d9:
              param_4 = (LONG *)((uint)param_4 & 0xffffff);
            }
            else {
              pvVar10 = (LPCVOID)(*piVar2 + 0xabfa1 + uVar9);
              uVar3 = FUN_10002a90(pvVar10,(LPCVOID)0x1);
              lpBaseAddress = (LPVOID)(-(uint)((uVar3 & 0xff) != 0) & (uint)pvVar10);
              if ((lpBaseAddress == (LPVOID)0x0) || (0x1f < (byte)param_3)) goto LAB_100027d9;
              lpNumberOfBytesWritten = &param_1;
              param_1 = (HWND)0x0;
              nSize = 1;
              lpBuffer = &param_3;
              hProcess = GetCurrentProcess();
              BVar6 = WriteProcessMemory(hProcess,lpBaseAddress,lpBuffer,nSize,
                                         (SIZE_T *)lpNumberOfBytesWritten);
              if ((BVar6 == 0) || (param_1 != (HWND)0x1)) goto LAB_100027d9;
              bVar11 = param_4._3_1_ == '\0';
              param_4 = (LONG *)CONCAT13(1,param_4._0_3_);
              if (bVar11) goto LAB_100027d9;
            }
            uVar9 = uVar9 + 0x1b;
            param_2 = param_2 + 1;
          } while (uVar9 < 0x597);
          BVar6 = IsWindow((HWND)piVar2[2]);
          if ((((BVar6 == 0) || (WVar7 = SendMessageW((HWND)piVar2[2],0x188,0,0), (int)WVar7 < 0))
              || (WVar7 = SendMessageW((HWND)piVar2[2],0x199,WVar7,0), (int)WVar7 < 0)) ||
             (0x34 < WVar7)) {
            WVar7 = 0xffffffff;
          }
          FUN_100028c0(piVar2,WVar7);
          FUN_10002d20(piVar2);
          lpString = L"已恢复打开编辑器时的全部兵种范围。";
          if (param_4._3_1_ == '\0') {
            lpString = L"部分兵种范围恢复失败。";
          }
          BVar6 = IsWindow((HWND)piVar2[7]);
          if (BVar6 != 0) {
            SetWindowTextW((HWND)piVar2[7],lpString);
          }
          break;
        case 0x3ee:
          goto switchD_100026b1_caseD_3ee;
        default:
          goto switchD_100026b1_default;
        }
        return 0;
      }
    }
  }
switchD_100026b1_default:
  LVar8 = DefWindowProcW(hWnd,uVar9,param_3,(LPARAM)param_4);
  return LVar8;
}

