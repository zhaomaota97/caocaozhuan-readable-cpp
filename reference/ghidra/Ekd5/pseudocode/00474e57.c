/* Ghidra pseudocode, not original source. Address: 00474e57 */

UINT FUN_00474e57(HWND param_1,uint param_2,HWND param_3,uint param_4)

{
  bool bVar1;
  BOOL BVar2;
  undefined3 extraout_var;
  uint uVar3;
  UINT UVar4;
  
  if (param_2 < 6) {
    if (param_2 == 5) {
      FUN_0047bf83(param_1,(WPARAM)param_3,param_4);
      UVar4 = DefWindowProcA(param_1,5,(WPARAM)param_3,param_4);
      return UVar4;
    }
  }
  else if (param_2 < 0x22) {
    if (param_2 == 0x21) {
      bVar1 = FUN_0040b922();
      if ((CONCAT31(extraout_var,bVar1) != 0) && (uVar3 = FUN_00425c37(0x497fb0), 0x38 < uVar3)) {
        return 2;
      }
    }
    else if (param_2 == 0x14) {
      return 0;
    }
  }
  else if (param_2 < 0x48) {
    if (param_2 == 0x47) {
      FUN_0041f84f(param_1);
    }
    else if (param_2 == 0x24) {
      FUN_0047bde5(param_1,param_4);
      return 0;
    }
  }
  else if (param_2 < 0xa4) {
    if (param_2 == 0xa3) {
      if ((param_3 == (HWND)0x2) &&
         (uVar3 = GetWindowLongA(param_1,-0x10), (uVar3 & 0x10000) != 0x10000)) {
        return 0;
      }
    }
    else if (param_2 == 0x4e) {
      if (*(int *)(param_4 + 8) == -0x208) {
        uVar3 = *(uint *)(param_4 + 4);
        if (uVar3 < 0x9cd4) {
          if (uVar3 == 0x9cd3) {
            *(undefined **)(param_4 + 0xc) = &DAT_0048e8f8;
          }
          else {
            switch(uVar3) {
            case 0x65:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e8d0;
              break;
            case 0x66:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e8d8;
              break;
            case 0x68:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e8c4;
              break;
            case 0x69:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e8ec;
              break;
            case 0x6a:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e924;
              break;
            case 0x6b:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e8e0;
              break;
            case 0x6c:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e940;
              break;
            case 0x6d:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e94c;
              break;
            case 0x6e:
              *(undefined **)(param_4 + 0xc) = &DAT_0048e930;
            }
          }
        }
        else if (uVar3 == 0x9cd6) {
          *(undefined **)(param_4 + 0xc) = &DAT_0048e908;
        }
        else if (uVar3 == 0x9cd7) {
          *(undefined **)(param_4 + 0xc) = &DAT_0048e918;
        }
      }
    }
  }
  else if (param_2 < 0x207) {
    if (param_2 < 0x200) {
      if (param_2 == 0x111) {
        UVar4 = FUN_00474c59(param_1,0x111,(uint)param_3);
        return UVar4;
      }
      if (param_2 == 0x112) {
        if (param_3 == (HWND)0xf020) {
          FUN_0047bd26();
          BVar2 = IsWindowVisible(DAT_004b5fd8);
          if (BVar2 != 0) {
            DAT_004b6a74 = 1;
            ShowWindow(DAT_004b5fd8,0);
          }
        }
        else if (param_3 == (HWND)0xf030) {
          FUN_0047bd6e();
        }
        else if ((param_3 == (HWND)0xf120) && (FUN_0047bd9d(), DAT_004b6a74 != 0)) {
          DAT_004b6a74 = 0;
          ShowWindow(DAT_004b5fd8,5);
        }
      }
      else if (param_2 == 0x113) {
        FUN_00449c9f();
      }
    }
    else {
      FUN_004260b2(&DAT_00497fb0,param_1,param_2,param_4);
    }
  }
  else if (param_2 == 0x311) {
    FUN_0047257e(param_1);
  }
  else if (param_2 == 0x3b9) {
    FUN_0041f838((int)param_3,param_4);
  }
  else if (param_2 == 0x401) {
    SendMessageA(DAT_004b6a8c,5,(WPARAM)param_3,param_4);
  }
  UVar4 = FUN_0047ef5f(param_1,param_2,param_3,param_4);
  return UVar4;
}

