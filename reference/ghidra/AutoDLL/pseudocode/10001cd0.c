/* Ghidra pseudocode, not original source. Address: 10001cd0 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

LRESULT FUN_10001cd0(HWND param_1,UINT param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  short sVar2;
  WNDPROC lpPrevWndFunc;
  int iVar3;
  uint uVar4;
  uint uVar5;
  LRESULT LVar6;
  undefined4 *puVar7;
  bool bVar8;
  
  lpPrevWndFunc = DAT_1001eefc;
  if (param_2 == 0x111) {
    if (param_3 >> 0x10 == 0) {
      sVar2 = (short)param_3;
      if ((ushort)(sVar2 + 0x8180U) < 4) {
        param_4 = 1;
        if (sVar2 == 0x7e81) {
          param_4 = 2;
        }
        else if (sVar2 == 0x7e82) {
          param_4 = 3;
        }
        else if (sVar2 == 0x7e83) {
          param_4 = 5;
        }
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9b4);
        iVar3 = (*DAT_1001e9a4)();
        uVar4 = 0;
        LOCK();
        if (DAT_1001e000 != 0) {
          uVar4 = DAT_1001e000;
        }
        UNLOCK();
        lVar1 = (ulonglong)uVar4 * (ulonglong)(uint)(iVar3 - _DAT_1001e9e4);
        uVar5 = (uint)lVar1;
        bVar8 = CARRY4(_DAT_1001e9e8,uVar5);
        _DAT_1001e9e8 = _DAT_1001e9e8 + uVar5;
        _DAT_1001e9ec =
             _DAT_1001e9ec +
             ((int)uVar4 >> 0x1f) * (iVar3 - _DAT_1001e9e4) + (int)((ulonglong)lVar1 >> 0x20) +
             (uint)bVar8;
        LOCK();
        DAT_1001e000 = param_4;
        UNLOCK();
        _DAT_1001e9e4 = iVar3;
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9b4);
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9cc);
        uVar4 = 0;
        if (DAT_1001eef0 != 0) {
          puVar7 = &DAT_1001e9fc;
          do {
            uVar5 = puVar7[-1];
            if ((1 < param_4) && (uVar5 = uVar5 / param_4, uVar5 == 0)) {
              uVar5 = 1;
            }
            (*DAT_1001e9ac)(puVar7[-3],puVar7[-2],uVar5,*puVar7);
            uVar4 = uVar4 + 1;
            puVar7 = puVar7 + 5;
          } while (uVar4 < DAT_1001eef0);
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9cc);
        FUN_100010a0(param_1);
        return 0;
      }
      if (sVar2 == 0x7e90) {
        FUN_10002b00(param_1,DAT_1001e998);
        return 0;
      }
    }
  }
  else {
    if (param_2 == 0x85a1) {
      FUN_100010a0(param_1);
      return 0;
    }
    if (param_2 == 0x117) {
      FUN_100010a0(param_1);
    }
    else if ((param_2 == 0x82) && (param_1 == DAT_1001eef8)) {
      DAT_1001eef8 = (HWND)0x0;
      DAT_1001eefc = (WNDPROC)0x0;
      if (lpPrevWndFunc != (WNDPROC)0x0) {
        SetWindowLongW(param_1,-4,(LONG)lpPrevWndFunc);
        LVar6 = CallWindowProcW(lpPrevWndFunc,param_1,0x82,param_3,param_4);
        return LVar6;
      }
      goto LAB_10001ed0;
    }
  }
  if (DAT_1001eefc != (WNDPROC)0x0) {
    LVar6 = CallWindowProcW(DAT_1001eefc,param_1,param_2,param_3,param_4);
    return LVar6;
  }
LAB_10001ed0:
  LVar6 = DefWindowProcW(param_1,param_2,param_3,param_4);
  return LVar6;
}

